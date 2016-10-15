/***********************************************
* Filename:  		2DContext.cpp
* Date:      		10/7/15
* Mod. Date: 		10/7/15
* Mod. Initials:	DKR
* Author:    		David Rasmussen
* Purpose:   		A render context to render
2D objects
************************************************/

#include "2DContext.h"
#include "../ObjectEngine/RenderComponent.h"
#include "../ObjectEngine/SpriteRenderer.h"
#include "../ObjectEngine/TextRenderer.h"

#include "Compiled Shaders\S2DVS.csh"
#include "Compiled Shaders\S2DGS.csh"
#include "Compiled Shaders\S2DPS.csh"

using namespace DirectX;

C2DContext::C2DContext() {}

C2DContext::~C2DContext()
{
	Shutdown();
}

void C2DContext::Initialize(TInitContexInfo &_InitInfo)
{
	CBaseContext::Initialize(_InitInfo);

	// Create Shaders
	if (!DXCall(m_pDevice->CreateVertexShader(S2DVS, sizeof(S2DVS), nullptr, &m_pVertexShader)))
		Log("Failed to create 2D Vertex Shader");
	DXName(m_pVertexShader, "2D Vertex Shader");

	if (!DXCall(m_pDevice->CreateGeometryShader(S2DGS, sizeof(S2DGS), nullptr, &m_pGeometryShader)))
		Log("Failed to create 2D Geometry Shader");
	DXName(m_pGeometryShader, "2D Geometry Shader");

	if (!DXCall(m_pDevice->CreatePixelShader(S2DPS, sizeof(S2DPS), nullptr, &m_pPixelShader)))
		Log("Failed to create 2D Pixel Shader");
	DXName(m_pPixelShader, "2D Pixel Shader");

	// Declare Input Layout Description
	D3D11_INPUT_ELEMENT_DESC InputLayoutDesc[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 }
	};
	UINT numElementsInLayout = ARRAYSIZE(InputLayoutDesc);

	// Create the Input Layout with its Description
	if (!DXCall(m_pDevice->CreateInputLayout(InputLayoutDesc, 1, S2DVS, sizeof(S2DVS), &m_pInputLayout)))
		Log("Failed creating 2D Input Layout");
	DXName(m_pInputLayout, "2D Input Layout");

	// Make the objects constant buffer
	D3D11_BUFFER_DESC constantBufferDescription;
	ZeroMemory(&constantBufferDescription, sizeof(D3D11_BUFFER_DESC));
	constantBufferDescription.ByteWidth = sizeof(T2DInfo);
	constantBufferDescription.Usage = D3D11_USAGE_DYNAMIC;
	constantBufferDescription.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	constantBufferDescription.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	if (!DXCall(m_pDevice->CreateBuffer(&constantBufferDescription, nullptr, &m_pHUDConstantBuffer)))
		Log("Failed creating HUD Constant Buffer");

	DXName(m_pHUDConstantBuffer, "HUD Constant Buffer");

	D3D11_BLEND_DESC blendStateDescription;
	ZeroMemory(&blendStateDescription, sizeof(D3D11_BLEND_DESC));
	blendStateDescription.RenderTarget[0].BlendEnable = TRUE;

	blendStateDescription.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	blendStateDescription.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	blendStateDescription.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;

	blendStateDescription.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	blendStateDescription.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
	blendStateDescription.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;

	blendStateDescription.RenderTarget[0].RenderTargetWriteMask = 0x0f;

	if (!DXCall(m_pDevice->CreateBlendState(&blendStateDescription, &m_pBlendState)))
		Log("Failed creating Blend State");

	DXName(m_pBlendState, "Transparent 2D Blend State");
}

void C2DContext::MakeCommandList(CRenderComponent* _cRenderComponent)
{
	if (_cRenderComponent->GetContextType() == eContextType::Object2D)
	{
		SpriteRenderer* pSprite = dynamic_cast<SpriteRenderer*>(_cRenderComponent);

		ID3D11Buffer *GSConstantBuffers[] = { m_pHUDConstantBuffer };
		UINT numConstantBuffers = ARRAYSIZE(GSConstantBuffers);

		m_pDeferredContext->GSSetConstantBuffers(0, numConstantBuffers, GSConstantBuffers);

		// Set the Shaders
		m_pDeferredContext->VSSetShader(m_pVertexShader, nullptr, 0);
		m_pDeferredContext->GSSetShader(m_pGeometryShader, nullptr, 0);
		m_pDeferredContext->PSSetShader(m_pPixelShader, nullptr, 0);

		// Set the object's vertex buffer
		std::string textureID = _cRenderComponent->GetTextureID();
		ID3D11Buffer *VertexBuffers[] = { pSprite->GetVertexBuffer() };
		ID3D11ShaderResourceView *SRVs[] = { GetAssetManager()->GetAsset(textureID)->d3dTexture };
		UINT	numVertexBuffers = ARRAYSIZE(VertexBuffers),
			numSRVs = ARRAYSIZE(SRVs),
			pStrides[] = { sizeof(TVERTEX) },
			pOffsets[] = { 0 };
		m_pDeferredContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_POINTLIST);
		m_pDeferredContext->IASetVertexBuffers(0, numVertexBuffers, VertexBuffers, pStrides, pOffsets);
		//m_pDeferredContext->IASetIndexBuffer(pSprite->GetIndexBuffer(), DXGI_FORMAT_R32_UINT, 0);

		float			Blend[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
		m_pDeferredContext->OMSetBlendState(m_pBlendState, Blend, 0xffffffff);

		m_pDeferredContext->PSSetShaderResources(0, numSRVs, SRVs);
		m_pDeferredContext->PSSetSamplers(0, 1, &m_pRenderManager->m_pClampSampler);

		// Draw
		m_pDeferredContext->Draw(1, 0);
	}
}

void C2DContext::ManageBuffers(ID3D11DeviceContext* _pContext, CRenderComponent* _pComponent)
{
	SpriteRenderer* pSprite = dynamic_cast<SpriteRenderer*>(_pComponent);

	D3D11_MAPPED_SUBRESOURCE mapSubresource;
	ZeroMemory(&mapSubresource, sizeof(D3D11_MAPPED_SUBRESOURCE));
	_pContext->Map(m_pHUDConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapSubresource);
	memcpy(mapSubresource.pData, &(pSprite->Get2DInfo().tInfo), sizeof(T2DInfo));
	_pContext->Unmap(m_pHUDConstantBuffer, 0);

	ID3D11ShaderResourceView *SRVs[] = { GetAssetManager()->GetAsset(_pComponent->GetTextureID())->d3dTexture };
	UINT	numSRVs = ARRAYSIZE(SRVs);

	_pContext->PSSetShaderResources(0, numSRVs, SRVs);
}

void C2DContext::Shutdown()
{

	CBaseContext::Shutdown();
	SAFE_RELEASE(m_pGeometryShader);
	SAFE_RELEASE(m_pHUDConstantBuffer);
	SAFE_RELEASE(m_pBlendState);
	SAFE_RELEASE(m_pBatchContext);
	//if (m_pBatch)
	//{
	//	delete m_pBatch;
	//	m_pBatch = nullptr;
	//}
}

// Personal Methods
void C2DContext::BeginRender()
{
	m_pBatch->Begin();// DirectX::SpriteSortMode::SpriteSortMode_Deferred, 0, m_pSamplerState);
}

void C2DContext::Render(CRenderComponent* _pComponent)
{
	switch (_pComponent->GetContextType())
	{
	case eContextType::Object2D:
		Log("ERROR: Unexpected case in C2DContext::Render");
		break;
	case Text2D:
	{
		TextRenderer* pSprite = dynamic_cast<TextRenderer*>(_pComponent);
		RenderText(pSprite);
	}
	break;
	default:
		Log("ERROR: Unexpected case in C2DContext::Render");
		break;
	};
}

void C2DContext::EndRender()
{
	m_pBatch->End();
}

void C2DContext::RenderText(TextRenderer* _textRenderer)
{
	T2DInfo& _info = _textRenderer->Get2DInfo().tInfo;

	XMFLOAT2 xPos, newPos;

	xPos.x = _info.vScreenPos.x;
	xPos.y = _info.vScreenPos.y;
	SpriteFont *pCurrentFont = GetAssetManager()->GetAsset(_textRenderer->GetFont());

	float halfW = GetScreenWidth() / 2, halfH = GetScreenHeight() / 2;

	if (xPos.x < 0)
		newPos.x = (1 + xPos.x) * halfW;
	else if (xPos.x > 0)
		newPos.x = xPos.x * halfW + halfW;
	else
		newPos.x = halfW;

	if (xPos.y > 0)
		newPos.y = (1 - xPos.y) * halfH;
	else if (xPos.y < 0)
		newPos.y = -1 * xPos.y * halfH + halfH;
	else
		newPos.y = halfH;

	//m_pBatchContext->RSSetViewports(1, m_tViewport);
	//m_pBatchContext->OMSetRenderTargets(1, &m_pScreenRTV.p, m_pScreenDSV.p);
	XMVECTORF32 tempColor = { _info.v4Color.x, _info.v4Color.y, _info.v4Color.z, _info.v4Color.w };
	pCurrentFont->DrawString(
		m_pBatch, _textRenderer->GetText(), newPos, tempColor,
		0.0f, { 0.0f, 0.0f }, _textRenderer->GetTextScale());
}

void C2DContext::SetUpBatch(ID3D11DeviceContext *pContext)
{
	m_pBatchContext = pContext;
	m_pBatch = new SpriteBatch(m_pBatchContext);
	//m_pBatch->SetViewport(*m_tViewport);
}
