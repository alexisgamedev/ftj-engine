#include "FTJ_RenderManager.h"
#include "../Asset/AssetManager.h"

//SHADERS
#include "..\..\Assets\Shaders\CompiledShaders\Trivial_GS.csh"

#include "..\..\Assets\Shaders\CompiledShaders\Texture_VS.csh"
#include "..\..\Assets\Shaders\CompiledShaders\Instance_VS.csh"
#include "..\..\Assets\Shaders\CompiledShaders\Skybox_VS.csh"
#include "..\..\Assets\Shaders\CompiledShaders\BumpedSpecularDiff.csh"

#include "..\..\Assets\Shaders\CompiledShaders\Skybox_PS.csh"
#include "..\..\Assets\Shaders\CompiledShaders\Texture_PS.csh"
#include "..\..\Assets\Shaders\CompiledShaders\Trivial_PS.csh"
#include "..\..\Assets\Shaders\CompiledShaders\DirectionalLight_PS.csh"
#include "..\..\Assets\Shaders\CompiledShaders\BumpedSpecularDiff_PS.csh"

//MODEL RELATED
#include "../Entity/GameObject.h"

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
		//auto fda = hr;
		// TODO: PART 1 STEP 5

		viewports = new D3D11_VIEWPORT[1];
		viewports[0].TopLeftX =
		viewports[0].TopLeftY = 0;
		viewports[0].Width = (float)_windowWidth;
		viewports[0].Height = (float)_windowHeight;
		viewports[0].MinDepth = 0;
		viewports[0].MaxDepth = 1;

#pragma endregion

		//CONSTANT BUFFER
#if 1
		memset(&bufferDesc, 0, sizeof(D3D11_BUFFER_DESC));
		bufferDesc.Usage = D3D11_USAGE::D3D11_USAGE_DYNAMIC;// D3D11_USAGE::D3D11_USAGE_DEFAULT;
		bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;//NULL;
		bufferDesc.ByteWidth = sizeof(SEND_TO_VRAM);
		bufferDesc.StructureByteStride = 0;

		toShader.matrices[0] = XMMatrixTranslation(4, -1, 4);
		toShader.matrices[1] = XMMatrixTranslation(-4, -1, 4);
		toShader.matrices[2] = XMMatrixTranslation(4, -1, -4);
		toShader.matrices[3] = XMMatrixTranslation(-4, -1, -4);

		memset(&pInitial, 0, sizeof(D3D11_SUBRESOURCE_DATA));
		pInitial.pSysMem = &toShader;
		pInitial.SysMemPitch = 0; //sizeof(SEND_TO_VRAM);
		pInitial.SysMemSlicePitch = 0;// 1;

		hr = device->CreateBuffer(&bufferDesc, &pInitial, &constantBuffer);

#endif
		//CONSTANT BUFFER SCENE
#if 1
		m_Camera.GetSceneBuffer()->worldMatrix = XMMatrixIdentity();


		float nearPlane = 0.1f;
		float farPlane = 500.f;
		float FOV = 65.f / 180.f* 3.1416f;
		float aspectRatio = (float)_windowWidth / _windowHeight;

		float YScale = 1 / (tan(0.6f * FOV));
		float XScale = YScale * aspectRatio;

		m_Camera.GetSceneBuffer()->projMatrix = XMMatrixPerspectiveFovLH(FOV, aspectRatio, nearPlane, farPlane);

		memset(&bufferDesc, 0, sizeof(D3D11_BUFFER_DESC));
		bufferDesc.Usage = D3D11_USAGE::D3D11_USAGE_DYNAMIC;// D3D11_USAGE::D3D11_USAGE_DEFAULT;
		bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;//NULL;
		bufferDesc.ByteWidth = sizeof(SCENE_BUFFER);
		bufferDesc.StructureByteStride = 0;

		memset(&pInitial, 0, sizeof(D3D11_SUBRESOURCE_DATA));
		pInitial.pSysMem = m_Camera.GetSceneBuffer();
		pInitial.SysMemPitch = 0; //sizeof(SEND_TO_VRAM);
		pInitial.SysMemSlicePitch = 0;// 1;

		hr = device->CreateBuffer(&bufferDesc, &pInitial, &constantBufferScene);

		//PIXEL CBUFFER
		sceneToPS.lightDirection.x = 0.2f;
		sceneToPS.lightDirection.y = -0.5f;
		sceneToPS.lightDirection.z = 0.5f;
		sceneToPS.lightDirection.w = 0.f;

		sceneToPS.lightPosition.x = 0.f;
		sceneToPS.lightPosition.y = 2.f;
		sceneToPS.lightPosition.z = 0.f;
		sceneToPS.lightPosition.w = 1.f;

		sceneToPS.spotPosition.x = 0.f;
		sceneToPS.spotPosition.y = 1.5f;
		sceneToPS.spotPosition.z = -2.f;
		sceneToPS.spotPosition.w = 0.f;

		sceneToPS.spotDirection.x = 0.f;
		sceneToPS.spotDirection.y = -1.f;
		sceneToPS.spotDirection.z = 0.f;
		sceneToPS.spotDirection.w = 0.f;

		memset(&bufferDesc, 0, sizeof(D3D11_BUFFER_DESC));
		bufferDesc.Usage = D3D11_USAGE::D3D11_USAGE_DYNAMIC;// D3D11_USAGE::D3D11_USAGE_DEFAULT;
		bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;//NULL;
		bufferDesc.ByteWidth = sizeof(SCENE_TO_PS);
		bufferDesc.StructureByteStride = 0;

		memset(&pInitial, 0, sizeof(D3D11_SUBRESOURCE_DATA));
		pInitial.pSysMem = &sceneToPS;
		pInitial.SysMemPitch = 0; //sizeof(SEND_TO_VRAM);
		pInitial.SysMemSlicePitch = 0;// 1;

		hr = device->CreateBuffer(&bufferDesc, &pInitial, &pixelCBuffer);

#endif
		//m_pAssetManager = new CAssetManager();
		//m_pAssetManager->Initialize(device);

#pragma region DEPTH_BUFFER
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

		//context->OMSetDepthStencilState(DSV, 0);
		D3D11_RASTERIZER_DESC rasterDesc;
		memset(&rasterDesc, 0, sizeof(D3D11_RASTERIZER_DESC));

		rasterDesc.FillMode = D3D11_FILL_MODE::D3D11_FILL_SOLID;
		rasterDesc.CullMode = D3D11_CULL_MODE::D3D11_CULL_BACK;
		rasterDesc.FrontCounterClockwise = false;
		rasterDesc.DepthClipEnable = true;

		hr = device->CreateRasterizerState(&rasterDesc, &rasterState);
		context->OMSetRenderTargets(1, &RTV, DSV);

#pragma endregion

#pragma region TEXTURE_LOAD


#pragma region LAYOUT
		// ADD SHADERS TO PROJECT, SET BUILD OPTIONS & COMPILE
		hr = device->CreateVertexShader(Instance_VS, sizeof(Instance_VS), NULL, &VSInstace);
		hr = device->CreateVertexShader(Texture_VS, sizeof(Texture_VS), NULL, &VStexture);
		hr = device->CreatePixelShader(DirectionalLight_PS, sizeof(DirectionalLight_PS), NULL, &PStexture);
		hr = device->CreatePixelShader(Texture_PS, sizeof(Texture_PS), NULL, &PSunlit);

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

		//float borderColor[4] = {1.f,1.f,1.f,1.f};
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

#pragma region CUBEMAP
		//CreateDDSTextureFromFile(device, L"skybox.dds", NULL, &cubemapSRV, 6);

		hr = device->CreateVertexShader(Skybox_VS, sizeof(Skybox_VS), NULL, &VScubemap);
		hr = device->CreatePixelShader(Skybox_PS, sizeof(Skybox_PS), NULL, &PScubemap);

		memset(&rasterDesc, 0, sizeof(D3D11_RASTERIZER_DESC));
		rasterDesc.FillMode = D3D11_FILL_MODE::D3D11_FILL_SOLID;
		rasterDesc.CullMode = D3D11_CULL_MODE::D3D11_CULL_BACK;
		rasterDesc.FrontCounterClockwise = true;
		rasterDesc.DepthClipEnable = true;
		hr = device->CreateRasterizerState(&rasterDesc, &skyboxRasterState);
#pragma endregion

	}

	void CRenderManager::Terminate()
	{
		//m_pAssetManager->Terminate();
		//delete m_pAssetManager;

		delete[]viewports;

		//GS
		GStexture->Release();
		cbufferGS->Release();

		//Advanced 

		VSadvanced->Release();
		PSadvanced->Release();

		//SKYBOX
		VScubemap->Release();
		PScubemap->Release();
		skyboxRasterState->Release();

		//RTT
		PSunlit->Release();
		pixelCBuffer->Release();

		constantBuffer->Release();
		constantBufferScene->Release();

		depthBuffer->Release();
		DSV->Release();
		rasterState->Release();
		samplerState->Release();

		VSInstace->Release();
		VStexture->Release();
		PStexture->Release();
		layoutTexture->Release();

		swapchain->Release();
		device->Release();
		RTV->Release();
		context->Release();
	}

	void CRenderManager::Render()
	{
		context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY::D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		context->IASetInputLayout(layoutTexture);
		float clearColor[4] = { 0.5f, 5.f, 1.f, 1.f };
		context->RSSetViewports(1, viewports);

		//SKYBOX
#if 0
		context->GSSetShader(nullptr, 0, 0);

		clearColor[0] = 0.f;
		clearColor[1] = 0.f;
		clearColor[2] = 1.f;
		context->IASetInputLayout(layoutTexture);
		context->RSSetState(skyboxRasterState);
		context->OMSetRenderTargets(1, &RTV, DSV);
		context->ClearRenderTargetView(RTV, clearColor);

		context->VSSetShader(VScubemap, 0, 0);
		context->PSSetShader(PScubemap, 0, 0);

		context->PSSetShaderResources(0, 1, &m_pAssetManager->GetTexture(L"skybox.dds")->m_pSRV);

		XMVECTOR tempView = m_Camera.GetPosition();
		XMMATRIX tempWorld = m_Camera.GetSceneBuffer()->worldMatrix;

		m_Camera.GetSceneBuffer()->worldMatrix = XMMatrixIdentity();
		m_Camera.GetSceneBuffer()->worldMatrix.r[3] = tempView;
		ReMap(context);

		context->PSSetSamplers(0, 1, &samplerState);
		m_pAssetManager->GetMesh("box.obj")->Draw(context);

		m_Camera.GetSceneBuffer()->worldMatrix = tempWorld;
		context->ClearDepthStencilView(DSV, D3D11_CLEAR_FLAG::D3D11_CLEAR_DEPTH, 1.0f, 0);
#endif
		//END CUBE

		//3RD TYPE OF DRAW CALLS: not instanced
		context->RSSetState(rasterState);

		context->VSSetShader(VStexture, nullptr, 0);

		context->PSSetSamplers(0, 1, &samplerState);
		context->PSSetShader(PStexture, nullptr, 0);


		for (size_t i = 0; i < m_vRenderableObjects.size(); i++)
		{
			CMesh* pMesh = m_vRenderableObjects[i]->GetMesh();
			Texture* pTexture = m_vRenderableObjects[i]->GetTexture();
			if (pMesh && m_vRenderableObjects[i]->IsVisible())
			{
				m_Camera.GetSceneBuffer()->worldMatrix
					= m_vRenderableObjects[i]->CalculateWorldMatrix();

				//PS DATA
				context->PSSetShaderResources(0, 1, &pTexture->m_pSRV);

				ReMap(context);
				pMesh->Draw(context);
			}
		}

		//PRESENT
		swapchain->Present(0, 0);
		context->OMSetRenderTargets(0, NULL, NULL);
		ID3D11ShaderResourceView *temp = nullptr;
		context->PSSetShaderResources(0, 1, &temp);
	}

	void CRenderManager::RegisterRenderableObject(CGameObject* _obj)
	{
		m_vRenderableObjects.push_back(_obj);
	}
	void CRenderManager::UnregisterRenderableObject(CGameObject* _obj)
	{
		//m_vRenderableObjects.erase(_obj);
	}

	CMesh* CRenderManager::FindMesh(std::string _meshName)
	{
		return nullptr;
		//return m_pAssetManager->GetMesh(_meshName);
	}
	Texture* CRenderManager::FindTexture(std::wstring _textureName)
	{
		return nullptr;
		//return m_pAssetManager->GetTexture(_textureName);
	}

	void CRenderManager::ReMap(ID3D11DeviceContext* c)
	{
		//MATRICES CBUFFER
		D3D11_MAPPED_SUBRESOURCE mapSub2;
		c->Map(constantBufferScene, 0, D3D11_MAP::D3D11_MAP_WRITE_DISCARD, 0, &mapSub2);
		memcpy(mapSub2.pData, m_Camera.GetSceneBuffer(), sizeof(SCENE_BUFFER));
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