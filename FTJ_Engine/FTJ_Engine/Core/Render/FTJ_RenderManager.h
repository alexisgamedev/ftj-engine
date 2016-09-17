#pragma once
#include "Camera.h"

#include <vector>
#include <cstring>

#include <d3d11.h>
#include <DirectXMath.h>

using namespace DirectX;

typedef unsigned int uint;


namespace FTJ
{
	class CAssetManager;
	class CMesh;
	class Texture;

	class CRenderComponent;

	class CRenderManager
	{

		static CRenderManager* m_pInstance;

		CRenderManager();
		~CRenderManager();

		CAssetManager*				m_pAssetManager;
		CCamera						m_Camera;

		ID3D11Device*					device;
		ID3D11DeviceContext*			context;
		ID3D11RenderTargetView*			RTV;
		IDXGISwapChain*					swapchain;
		D3D11_VIEWPORT*					viewports;

		ID3D11Texture2D*				depthBuffer;
		ID3D11DepthStencilView*			DSV;
		ID3D11SamplerState*				samplerState;

		//SHADERS
		ID3D11InputLayout*				layoutTexture;
		ID3D11VertexShader*				VStexture;
		ID3D11PixelShader*				PStexture;

		//CBUFFERS
		ID3D11Buffer*					pixelCBuffer;
		ID3D11Buffer*					constantBufferScene;

		struct LIGHT_BUFFER_PS
		{
			XMFLOAT4 lightDirection;
		};
		LIGHT_BUFFER_PS sceneToPS;

		std::vector<CRenderComponent*>		m_vRenderableObjects;
	public:

		static CRenderManager* GetInstance();

		void Initialize(HWND hWnd, int _windowWidth, int _windowHeight);
		void Terminate();

		void Render();
		void RegisterRenderableObject(CRenderComponent* _obj);
		void UnregisterRenderableObject(CRenderComponent* _obj);


		CMesh* FindMesh(std::string _meshName);
		Texture* FindTexture(std::wstring _textureName);

		CCamera* GetCamera() { return &m_Camera; }

	private:

		void ReMap(ID3D11DeviceContext* c);
	};

}