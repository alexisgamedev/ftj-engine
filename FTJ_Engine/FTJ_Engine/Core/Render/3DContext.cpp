/***********************************************
* Filename:  		3DContext.cpp
* Date:      		10/7/15
* Mod. Date: 		10/7/15
* Mod. Initials:	DKR
* Author:    		David Rasmussen
* Purpose:   		A render context to render
3D objects
************************************************/

#include "3DContext.h"
#include "../DXLog.h"
#include "Compiled Shaders\S3DPS.csh"
#include "Compiled Shaders\S3DVS.csh"
#include "../ObjectEngine/RenderComponent.h"
#include "../ObjectEngine/MeshRenderer.h"

#include "../Behaviors/CBomb.h"
#include "../ObjectEngine/GameObject.h"
#include "Lights\LightComponent.h"

C3DContext::C3DContext()
{

}

C3DContext::~C3DContext()
{
	Shutdown();
}

void C3DContext::Initialize(TInitContexInfo &_InitInfo)
{
	// Initialize parent
	CBaseContext::Initialize(_InitInfo);

	// Create Shaders
	if (!DXCall(m_pDevice->CreateVertexShader(S3DVS, sizeof(S3DVS), nullptr, &m_pVertexShader)))
		Log("Failed to create 3D Vertex Shader");
	DXName(m_pVertexShader, "3D Vertex Shader");

	if (!DXCall(m_pDevice->CreatePixelShader(S3DPS, sizeof(S3DPS), nullptr, &m_pPixelShader)))
		Log("Failed to create 3D Pixel Shader");
	DXName(m_pPixelShader, "3D Pixel Shader");

	// Declare Input Layout Description
	D3D11_INPUT_ELEMENT_DESC InputLayoutDesc[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "NORMALS", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 }
	};
	UINT numElementsInLayout = ARRAYSIZE(InputLayoutDesc);

	// Create the Input Layout with its Description
	if (!DXCall(m_pDevice->CreateInputLayout(InputLayoutDesc, numElementsInLayout, S3DVS, sizeof(S3DVS), &m_pInputLayout)))
		Log("Failed creating 3D Input Layout");
	DXName(m_pInputLayout, "3D Input Layout");

	// Make the objects constant buffer
	D3D11_BUFFER_DESC constantBufferDescription;
	ZeroMemory(&constantBufferDescription, sizeof(D3D11_BUFFER_DESC));
	constantBufferDescription.ByteWidth = sizeof(T3DVSConstantBuffer);
	constantBufferDescription.Usage = D3D11_USAGE_DYNAMIC;
	constantBufferDescription.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	constantBufferDescription.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	if (!DXCall(m_pDevice->CreateBuffer(&constantBufferDescription, nullptr, &m_pObjectConstantBuffer)))
		Log("Failed creating 3D Object Constant Buffer");

	DXName(m_pObjectConstantBuffer, "3D Object Constant Buffer");

	constantBufferDescription.ByteWidth = sizeof(T3DPSConstantBuffer);
	if (!DXCall(m_pDevice->CreateBuffer(&constantBufferDescription, nullptr, &m_pPSObjectCB)))
		Log("Failed creating Light Info Constant Buffer");
	DXName(m_pPSObjectCB, "PSObject Constant Buffer");

	constantBufferDescription.ByteWidth = sizeof(TLightInfoConstantBuffer);

	if (!DXCall(m_pDevice->CreateBuffer(&constantBufferDescription, nullptr, &m_pPSLightInfoCB)))
		Log("Failed creating Light Info Constant Buffer");

	DXName(m_pPSLightInfoCB, "Light Info Constant Buffer");

	constantBufferDescription.ByteWidth = sizeof(TDirectionalLightConstantBuffer);

	if (!DXCall(m_pDevice->CreateBuffer(&constantBufferDescription, nullptr, &m_pPSDirectionalLightsCB)))
		Log("Failed creating Directional Light Constant Buffer");

	DXName(m_pPSDirectionalLightsCB, "Directional Light Constant Buffer");

	constantBufferDescription.ByteWidth = sizeof(TPointLightConstantBuffer);

	if (!DXCall(m_pDevice->CreateBuffer(&constantBufferDescription, nullptr, &m_pPSPointLightsCB)))
		Log("Failed creating Point Light Constant Buffer");

	DXName(m_pPSPointLightsCB, "Point Light Constant Buffer");

	constantBufferDescription.ByteWidth = sizeof(TSpotLightConstantBuffer);

	if (!DXCall(m_pDevice->CreateBuffer(&constantBufferDescription, nullptr, &m_pPSSpotLightsCB)))
		Log("Failed creating Spot Light Constant Buffer");

	DXName(m_pPSSpotLightsCB, "Spot Light Constant Buffer");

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
		Log("Failed creating 3D Blend State");

	DXName(m_pBlendState, "Transparent Blend State");
}

void C3DContext::CastShadow(CRenderComponent* _cRenderComponent)
{
	if (_cRenderComponent->IsTransparent())
		return;

	MeshRenderer* pMeshRender = dynamic_cast<MeshRenderer*>(_cRenderComponent);

	//ManageBuffers(m_pDeferredContext, _cRenderComponent);
	ManageBuffers(m_pDeferredContext, pMeshRender);

	m_pDeferredContext->OMSetDepthStencilState(m_pDSState, 0);

	//RENDER SHADOWS
	ID3D11Buffer *VSConstantBuffers[] = {
		m_pObjectConstantBuffer, m_pSceneConstantBuffer };
	UINT numConstantBuffers = ARRAYSIZE(VSConstantBuffers);

	m_pDeferredContext->VSSetConstantBuffers(0, numConstantBuffers, VSConstantBuffers);

	ID3D11Buffer *PSConstantBuffers[] = { 0};
	UINT numPSConstantBuffers = ARRAYSIZE(PSConstantBuffers);
	m_pDeferredContext->PSSetConstantBuffers(0, numPSConstantBuffers, PSConstantBuffers);

	// Set the Shaders
	m_pDeferredContext->VSSetShader(m_pRenderManager->m_pShadowVS, nullptr, 0);
	m_pDeferredContext->GSSetShader(nullptr, nullptr, 0);
	//m_pDeferredContext->PSSetShader(NULL, NULL, 0);
	m_pDeferredContext->PSSetShader(m_pRenderManager->m_pShadowPS, nullptr, 0);

	// Set the object's vertex buffer
	std::string& textureID = pMeshRender->GetTextureID();
	ID3D11Buffer *VertexBuffers[] = { pMeshRender->GetVertexBuffer() };

	UINT	numVertexBuffers = ARRAYSIZE(VertexBuffers),
			pStrides[] = { sizeof(TVERTEX) },
			pOffsets[] = { 0 };
	m_pDeferredContext->IASetInputLayout(m_pInputLayout);
	m_pDeferredContext->IASetVertexBuffers(0, numVertexBuffers, VertexBuffers, pStrides, pOffsets);
	ID3D11Buffer* indexBuffer = pMeshRender->GetIndexBuffer();
	m_pDeferredContext->IASetIndexBuffer(indexBuffer, DXGI_FORMAT_R32_UINT, 0);

	//if (pMeshRender->IsTransparent())
	//	m_pDeferredContext->OMSetBlendState(m_pBlendState, nullptr, 0xffffffff);
	//else
	m_pDeferredContext->OMSetBlendState(nullptr, nullptr, 0xffffffff);

	ID3D11ShaderResourceView *temp = nullptr;
	m_pDeferredContext->PSSetShaderResources(0, 1, &temp);
	m_pDeferredContext->PSSetSamplers(0, 0, nullptr);

	m_pDeferredContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	m_pDeferredContext->DrawIndexed(pMeshRender->GetNumToDraw(), 0, 0);
}

void C3DContext::MakeCommandList(CRenderComponent* _cRenderComponent)
{
	MeshRenderer* pMeshRender = dynamic_cast<MeshRenderer*>(_cRenderComponent);

	ID3D11Buffer *VSConstantBuffers[] = { m_pObjectConstantBuffer, m_pSceneConstantBuffer, m_pPSLightInfoCB, m_pPSDirectionalLightsCB };
	UINT numConstantBuffers = ARRAYSIZE(VSConstantBuffers);

	m_pDeferredContext->VSSetConstantBuffers(0, numConstantBuffers, VSConstantBuffers);

	ID3D11Buffer *PSConstantBuffers[] = { m_pPSObjectCB, m_pPSLightInfoCB, m_pPSDirectionalLightsCB, m_pPSPointLightsCB, m_pPSSpotLightsCB, m_pSceneConstantBuffer };
	UINT numPSConstantBuffers = ARRAYSIZE(PSConstantBuffers);

	m_pDeferredContext->PSSetConstantBuffers(0, numPSConstantBuffers, PSConstantBuffers);

	// Set the Shaders
	m_pDeferredContext->VSSetShader(m_pVertexShader, nullptr, 0);
	m_pDeferredContext->GSSetShader(nullptr, nullptr, 0);
	m_pDeferredContext->PSSetShader(m_pPixelShader, nullptr, 0);

	// Set the object's vertex buffer
	std::string& textureID = _cRenderComponent->GetTextureID();
	ID3D11Buffer *VertexBuffers[] = { pMeshRender->GetVertexBuffer() };
	UINT	numVertexBuffers = ARRAYSIZE(VertexBuffers),
		pStrides[] = { sizeof(TVERTEX) },
		pOffsets[] = { 0 };
	m_pDeferredContext->IASetVertexBuffers(0, numVertexBuffers, VertexBuffers, pStrides, pOffsets);
	m_pDeferredContext->IASetIndexBuffer(pMeshRender->GetIndexBuffer(), DXGI_FORMAT_R32_UINT, 0);

	m_pDeferredContext->IASetInputLayout(m_pInputLayout);
	if (_cRenderComponent->IsTransparent())
	{
		m_pDeferredContext->OMSetDepthStencilState(m_pRenderManager->m_pParticleDSState, 0);
		m_pDeferredContext->OMSetBlendState(m_pBlendState, nullptr, 0xffffffff);
	}
	else
	{
		m_pDeferredContext->OMSetDepthStencilState(m_pDSState, 0);
		m_pDeferredContext->OMSetBlendState(nullptr, nullptr, 0xffffffff);
	}

	ID3D11ShaderResourceView *SRVs[] = { 
		GetAssetManager()->GetAsset(textureID)->d3dTexture, m_pRenderManager->m_pShadowSRV };
	m_pDeferredContext->PSSetShaderResources(0, ARRAYSIZE(SRVs), SRVs);

	m_pDeferredContext->PSSetSamplers(0, 1, &m_pRenderManager->m_pClampSampler);
	m_pDeferredContext->PSSetSamplers(1, 1, &m_pRenderManager->m_pWrapSampler);

	// Draw
	m_pDeferredContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	m_pDeferredContext->DrawIndexed(pMeshRender->GetNumToDraw(), 0, 0);
}

void C3DContext::Shutdown()
{
	CBaseContext::Shutdown();
	SAFE_RELEASE(m_pBlendState);
	SAFE_RELEASE(m_pPSLightInfoCB);
	SAFE_RELEASE(m_pPSDirectionalLightsCB);
	SAFE_RELEASE(m_pPSPointLightsCB);
	SAFE_RELEASE(m_pPSSpotLightsCB);
	SAFE_RELEASE(m_pPSObjectCB);
}
void C3DContext::ManageBuffers(ID3D11DeviceContext* _pContext, CRenderComponent* _pComponent)
{
	MeshRenderer* pMeshRender = dynamic_cast<MeshRenderer*>(_pComponent);

	D3D11_MAPPED_SUBRESOURCE mapSubresource;
	ZeroMemory(&mapSubresource, sizeof(D3D11_MAPPED_SUBRESOURCE));
	_pContext->Map(m_pPSObjectCB, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapSubresource);
	memcpy(mapSubresource.pData, &pMeshRender->Get3DInfo().tPSInfo, sizeof(T3DPSConstantBuffer));
	_pContext->Unmap(m_pPSObjectCB, 0);

	ZeroMemory(&mapSubresource, sizeof(D3D11_MAPPED_SUBRESOURCE));
	_pContext->Map(m_pObjectConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapSubresource);
	memcpy(mapSubresource.pData, pMeshRender->Get3DInfo().tConstantBufferInfo.pWorldMatrix, sizeof(T3DVSConstantBuffer));
	_pContext->Unmap(m_pObjectConstantBuffer, 0);

	ZeroMemory(&mapSubresource, sizeof(D3D11_MAPPED_SUBRESOURCE));
	_pContext->Map(m_pPSLightInfoCB, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapSubresource);
	memcpy(mapSubresource.pData, GetLightManager()->GetLightInfo(), sizeof(TLightInfoConstantBuffer));
	_pContext->Unmap(m_pPSLightInfoCB, 0);

	ZeroMemory(&mapSubresource, sizeof(D3D11_MAPPED_SUBRESOURCE));
	_pContext->Map(m_pPSDirectionalLightsCB, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapSubresource);
	memcpy(mapSubresource.pData, GetLightManager()->GetDirectionalLightBuffer(), sizeof(TDirectionalLightConstantBuffer));
	_pContext->Unmap(m_pPSDirectionalLightsCB, 0);

	ZeroMemory(&mapSubresource, sizeof(D3D11_MAPPED_SUBRESOURCE));
	_pContext->Map(m_pPSPointLightsCB, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapSubresource);
	memcpy(mapSubresource.pData, GetLightManager()->GetPointLight(), sizeof(TPointLightConstantBuffer));
	_pContext->Unmap(m_pPSPointLightsCB, 0);

	ZeroMemory(&mapSubresource, sizeof(D3D11_MAPPED_SUBRESOURCE));
	_pContext->Map(m_pPSSpotLightsCB, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapSubresource);
	memcpy(mapSubresource.pData, GetLightManager()->GetSpotLight(), sizeof(TSpotLightConstantBuffer));
	_pContext->Unmap(m_pPSSpotLightsCB, 0);
}