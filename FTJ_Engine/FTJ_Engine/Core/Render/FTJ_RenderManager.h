#pragma once
#include "Camera.h"

#include <vector>
#include <cstring>

#include <d3d11.h>
#include <DirectXMath.h>


using namespace DirectX;

typedef unsigned int uint;

#define NUMBER_VERTICES 20
#define CUBE_VERTICES 776

class CAssetManager;
class CMesh;
class Texture;

namespace FTJ
{
	class CGameObject;

	class CRenderManager
	{

		static CRenderManager* m_pInstance;

		CRenderManager();
		~CRenderManager();

		//CAssetManager*				m_pAssetManager;
		CCamera						m_Camera;


		// TODO: PART 1 STEP 2
		ID3D11Device*					device;
		ID3D11RenderTargetView*			RTV;
		ID3D11DeviceContext*			context;
		IDXGISwapChain*					swapchain;
		D3D11_VIEWPORT*					viewports;

		//SHADERS
		ID3D11VertexShader*				VSInstace;//INSTANCE BUFFER
		ID3D11VertexShader*				VStexture;//NO INSTANCE BUFFER
		ID3D11PixelShader*				PStexture;//LIT
		ID3D11PixelShader*				PSunlit;//UNLIT

		//CBUFFERS
		ID3D11Buffer*					pixelCBuffer;
		ID3D11Buffer*					constantBuffer;
		ID3D11Buffer*					constantBufferScene;
		// TODO: PART 3 STEP 2b

		struct SEND_TO_VRAM
		{
			XMMATRIX matrices[4];
		};
		SEND_TO_VRAM toShader;

		struct SCENE_TO_PS
		{
			XMFLOAT4 lightDirection;
			XMFLOAT4 lightPosition;

			XMFLOAT4 spotPosition;
			XMFLOAT4 spotDirection;
			XMFLOAT4 eyePos;
		};
		SCENE_TO_PS sceneToPS;

		// TODO: PART 3 STEP 4a

		ID3D11Texture2D*				depthBuffer;
		ID3D11DepthStencilView*			DSV;

		ID3D11RasterizerState*			skyboxRasterState;
		ID3D11RasterizerState*			rasterState;

		ID3D11SamplerState*				samplerState;
		ID3D11InputLayout*				layoutTexture;

		//SKYBOX
		ID3D11VertexShader*				VScubemap;
		ID3D11PixelShader*				PScubemap;
		ID3D11Texture2D*				skyboxTexture;

		SCENE_BUFFER					sceneToGS;
		ID3D11Buffer*					cbufferGS;
		ID3D11GeometryShader*			GStexture;


		//MULTI TEXTURING
		ID3D11PixelShader*				PSadvanced;//STAR
		ID3D11VertexShader*				VSadvanced;//STAR

		std::vector<CGameObject*>		m_vRenderableObjects;
	public:

		static CRenderManager* GetInstance();

		void Initialize(HWND hWnd, int _windowWidth, int _windowHeight);
		void Terminate();

		void Render();
		void RegisterRenderableObject(CGameObject* _obj);
		void UnregisterRenderableObject(CGameObject* _obj);


		CMesh* FindMesh(std::string _meshName);
		Texture* FindTexture(std::wstring _textureName);

		CCamera* GetCamera() { return &m_Camera; }

	private:

		void ReMap(ID3D11DeviceContext* c);
	};

}