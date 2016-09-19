#include "FTJ_RenderManager.h"

//ASSETS
#include "../Asset/AssetManager.h"
#include "Mesh.h"

//SHADERS
#include "..\..\Assets\Shaders\CompiledShaders\Texture_VS.csh"
#include "..\..\Assets\Shaders\CompiledShaders\Texture_PS.csh"

//Entity RELATED
#include "../Entity/EntityManager.h"
#include "../Entity/GameObject.h"
#include "../Entity/Transform.h"

#include "RenderComponent.h"
#include "Camera.h"

namespace FTJ
{

	CRenderManager* CRenderManager::m_pInstance = nullptr;

	CRenderManager* CRenderManager::GetInstance()
	{
		if (m_pInstance == nullptr)
			m_pInstance = new CRenderManager;
		return m_pInstance;
	}

	CRenderManager::CRenderManager(){}
	CRenderManager::~CRenderManager(){}

	void CRenderManager::Initialize(HWND hWnd, int _windowWidth, int _windowHeight)
	{
		D3D11_BUFFER_DESC bufferDesc;
		D3D11_SUBRESOURCE_DATA pInitial;

#pragma region INIT_DEVICE_SWAPCHAIN
		// TODO: PART 1 STEP 3a
		const D3D_FEATURE_LEVEL Levels[] =
		{
			D3D_FEATURE_LEVEL_11_0,
			D3D_FEATURE_LEVEL_10_1,
			D3D_FEATURE_LEVEL_10_0,
		};

		D3D_FEATURE_LEVEL level;
		DXGI_SWAP_CHAIN_DESC desc;
		memset(&desc, 0, sizeof(DXGI_SWAP_CHAIN_DESC));
		desc.OutputWindow = hWnd;
		desc.Windowed = true;
		desc.SampleDesc.Count = 1;
		desc.SampleDesc.Quality = 0;
		desc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

		desc.BufferDesc.Width = _windowWidth;
		desc.BufferDesc.Height = _windowHeight;
		desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		desc.BufferDesc.RefreshRate.Numerator = 60;
		desc.BufferDesc.RefreshRate.Denominator = 1;
		desc.BufferCount = 1;
		desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		desc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

		// TODO: PART 1 STEP 3b
		HRESULT hr = D3D11CreateDeviceAndSwapChain(
			NULL, D3D_DRIVER_TYPE::D3D_DRIVER_TYPE_HARDWARE, NULL, D3D11_CREATE_DEVICE_DEBUG,
			Levels, 3, D3D11_SDK_VERSION, &desc, &swapchain, &device, &level, &context);

		// TODO: PART 1 STEP 4
		ID3D11Texture2D* pBuffer;
		hr = swapchain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&pBuffer);

		hr = device->CreateRenderTargetView(pBuffer, NULL, &RTV);
		pBuffer->Release();//**

		viewports = new D3D11_VIEWPORT[1];
		viewports[0].TopLeftX =
		viewports[0].TopLeftY = 0;
		viewports[0].Width = (float)_windowWidth;
		viewports[0].Height = (float)_windowHeight;
		viewports[0].MinDepth = 0;
		viewports[0].MaxDepth = 1;

		context->RSSetViewports(1, &viewports[0]);

#pragma endregion

		//CONSTANT BUFFER SCENE/ CAMERA
#if 1
		tSceneBufferData.worldMatrix = XMMatrixIdentity();


		float nearPlane = 0.1f;
		float farPlane = 500.f;
		float FOV = 65.f / 180.f* 3.1416f;
		float aspectRatio = (float)_windowWidth / _windowHeight;

		float YScale = 1 / (tan(0.6f * FOV));
		float XScale = YScale * aspectRatio;

		tSceneBufferData.projMatrix = 
			XMMatrixPerspectiveFovLH(FOV, aspectRatio, nearPlane, farPlane);

		memset(&bufferDesc, 0, sizeof(D3D11_BUFFER_DESC));
		bufferDesc.Usage = D3D11_USAGE::D3D11_USAGE_DYNAMIC;// D3D11_USAGE::D3D11_USAGE_DEFAULT;
		bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;//NULL;
		bufferDesc.ByteWidth = sizeof(ShaderDefinitions::SCENE_BUFFER);
		bufferDesc.StructureByteStride = 0;

		memset(&pInitial, 0, sizeof(D3D11_SUBRESOURCE_DATA));
		pInitial.pSysMem = &tSceneBufferData;
		pInitial.SysMemPitch = 0; //sizeof(SEND_TO_VRAM);
		pInitial.SysMemSlicePitch = 0;// 1;

		hr = device->CreateBuffer(&bufferDesc, &pInitial, &constantBufferScene);

		//PIXEL CBUFFER
		sceneToPS.lightDirection.x = 0.2f;
		sceneToPS.lightDirection.y = -0.5f;
		sceneToPS.lightDirection.z = 0.5f;
		sceneToPS.lightDirection.w = 0.f;

		memset(&bufferDesc, 0, sizeof(D3D11_BUFFER_DESC));
		bufferDesc.Usage = D3D11_USAGE::D3D11_USAGE_DYNAMIC;// D3D11_USAGE::D3D11_USAGE_DEFAULT;
		bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;//NULL;
		bufferDesc.ByteWidth = sizeof(LIGHT_BUFFER_PS);
		bufferDesc.StructureByteStride = 0;

		memset(&pInitial, 0, sizeof(D3D11_SUBRESOURCE_DATA));
		pInitial.pSysMem = &sceneToPS;
		pInitial.SysMemPitch = 0; //sizeof(SEND_TO_VRAM);
		pInitial.SysMemSlicePitch = 0;// 1;

		hr = device->CreateBuffer(&bufferDesc, &pInitial, &pixelCBuffer);

#endif

#pragma region DEPTH BUFFER
		D3D11_TEXTURE2D_DESC descDepth;
		memset(&descDepth, 0, sizeof(D3D11_TEXTURE2D_DESC));
		descDepth.Width = _windowWidth;
		descDepth.Height = _windowHeight;
		descDepth.MipLevels = 1;
		descDepth.ArraySize = 1;
		descDepth.Format = DXGI_FORMAT_D32_FLOAT;
		descDepth.SampleDesc.Count = 1;
		descDepth.SampleDesc.Quality = 0;
		descDepth.Usage = D3D11_USAGE_DEFAULT;
		descDepth.BindFlags = D3D11_BIND_DEPTH_STENCIL;
		descDepth.CPUAccessFlags = 0;
		descDepth.MiscFlags = 0;

		D3D11_DEPTH_STENCIL_VIEW_DESC descDSV;
		memset(&descDSV, 0, sizeof(D3D11_DEPTH_STENCIL_VIEW_DESC));
		descDSV.Format = DXGI_FORMAT_D32_FLOAT;
		descDSV.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
		descDSV.Texture2D.MipSlice = 0;

		hr = device->CreateTexture2D(&descDepth, NULL, &depthBuffer);
		hr = device->CreateDepthStencilView(depthBuffer, &descDSV, &DSV);

		context->OMSetRenderTargets(1, &RTV, DSV);
#pragma endregion

#pragma region LAYOUT
		// ADD SHADERS TO PROJECT, SET BUILD OPTIONS & COMPILE
		hr = device->CreateVertexShader(Texture_VS, sizeof(Texture_VS), NULL, &VStexture);
		hr = device->CreatePixelShader(Texture_PS, sizeof(Texture_PS), NULL, &PStexture);

		// TODO: PART 2 STEP 8a
		D3D11_INPUT_ELEMENT_DESC vLayoutT[] =
		{
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "UV", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			//{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 }
		};
		// TODO: PART 2 STEP 8b
		hr = device->CreateInputLayout(vLayoutT, 3, Texture_VS, sizeof(Texture_VS), &layoutTexture);
#pragma endregion

#pragma region SAMPLER_STATE
		D3D11_SAMPLER_DESC samplerDesc;
		memset(&samplerDesc, 0, sizeof(D3D11_SAMPLER_DESC));
		samplerDesc.Filter = D3D11_FILTER::D3D11_FILTER_MIN_MAG_MIP_LINEAR;
		samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.MinLOD = (-FLT_MAX);
		samplerDesc.MaxLOD = (FLT_MAX);
		samplerDesc.MaxAnisotropy = 1;
		samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
		samplerDesc.BorderColor[0] = 1.f;
		samplerDesc.BorderColor[1] = 1.f;
		samplerDesc.BorderColor[2] = 1.f;
		samplerDesc.BorderColor[3] = 1.f;

		hr = device->CreateSamplerState(&samplerDesc, &samplerState);
#pragma endregion

		m_pAssetManager = new CAssetManager();
		m_pAssetManager->Initialize(device);
	}

	void CRenderManager::Terminate()
	{
		m_pAssetManager->Terminate();
		delete m_pAssetManager;

		pixelCBuffer->Release();
		constantBufferScene->Release();

		VStexture->Release();
		PStexture->Release();
		layoutTexture->Release();

		depthBuffer->Release();
		DSV->Release();
		samplerState->Release();

		delete[]viewports;

		swapchain->Release();
		RTV->Release();
		context->Release();
		device->Release();
	}

	void CRenderManager::Render(IGameScene* _sceneToRender)
	{
		float clearColor[4] = { 0.2f, 0.2f, 0.2f, 1.f };
		context->ClearRenderTargetView(RTV, clearColor);
		context->ClearDepthStencilView(DSV, D3D11_CLEAR_FLAG::D3D11_CLEAR_DEPTH, 1.0f, 0);

		context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY::D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		context->IASetInputLayout(layoutTexture);

		context->VSSetShader(VStexture, nullptr, 0);

		context->PSSetSamplers(0, 1, &samplerState);
		context->PSSetShader(PStexture, nullptr, 0);

		std::vector<CRenderComponent*>& m_vComponentsToRender 
			= m_mRenderableScenes[_sceneToRender].m_vPlayableNodes;

		int nCompsToRender = m_vComponentsToRender.size();
		for (int i = 0; i < nCompsToRender; i++)
		{
			CRenderComponent* renderComponent = m_vComponentsToRender[i];

			CMesh* pMesh = renderComponent->GetMesh();
			Texture* pTexture = renderComponent->GetTexture();

			if (pMesh && m_vComponentsToRender[i]->IsEnabled())
			{
				tSceneBufferData.worldMatrix = 
					renderComponent->GetTransform()->CalculateWorldMatrix();
				//m_Camera.GetSceneBuffer()->worldMatrix
				//	= m_vRenderableObjects[i]->GetGameObject()->CalculateWorldMatrix();

				//PS DATA
				context->PSSetShaderResources(0, 1, &pTexture->m_pSRV);

				ReMap(context);
				pMesh->Draw(context);
			}
		}

		//PRESENT
		swapchain->Present(0, 0);
	}

	void CRenderManager::RegisterRenderableObject(CRenderComponent* _renderComponent)
	{
		//todo
		IGameScene* scene = nullptr;
		//eGameState _state = _renderComponent->GetRenderState();
		switch (_renderComponent->GetDepth())
		{
		case eDepth::HUD:
			m_mRenderableScenes[_state].m_vHUDNodes.push_back(_renderComponent);
			break;
		case eDepth::Playable:
			m_mRenderableScenes[_state].m_vPlayableNodes.push_back(_renderComponent);
			break;
		default:
			//Log("ERROR: Unexpected case in CRenderManager::AddRenderNode");
			break;
		}
	}
	void CRenderManager::UnregisterRenderableObject(CRenderComponent* _obj)
	{
		//m_vRenderableObjects.erase(_obj);
	}

	CMesh* CRenderManager::FindMesh(std::string _meshName)
	{
		return m_pAssetManager->GetMesh(_meshName);
	}
	Texture* CRenderManager::FindTexture(std::wstring _textureName)
	{
		return m_pAssetManager->GetTexture(_textureName);
	}

	void CRenderManager::ReMap(ID3D11DeviceContext* c)
	{
		//MATRICES CBUFFER
		D3D11_MAPPED_SUBRESOURCE mapSub2;
		c->Map(constantBufferScene, 0, D3D11_MAP::D3D11_MAP_WRITE_DISCARD, 0, &mapSub2);
		memcpy(mapSub2.pData, &tSceneBufferData, sizeof(ShaderDefinitions::SCENE_BUFFER));
		c->Unmap(constantBufferScene, 0);
		c->VSSetConstantBuffers(1, 1, &constantBufferScene);

		//PIXEL CBUFFER
		D3D11_MAPPED_SUBRESOURCE mapSub3;
		c->Map(pixelCBuffer, 0, D3D11_MAP::D3D11_MAP_WRITE_DISCARD, 0, &mapSub3);
		memcpy(mapSub3.pData, &sceneToPS, sizeof(sceneToPS));
		c->Unmap(pixelCBuffer, 0);
		c->PSSetConstantBuffers(0, 1, &pixelCBuffer);
	}

}