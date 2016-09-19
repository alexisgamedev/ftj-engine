#pragma once

#include "FTJ_ShaderDefinitions.h"

#include <unordered_map>
#include <vector>
#include <cstring>

#include <d3d11.h>
#include <DirectXMath.h>
using namespace DirectX;

typedef unsigned int uint;


namespace FTJ
{
	//assets
	class CAssetManager;
	class CMesh;
	class Texture;

	//components
	class CRenderComponent;
	class CCamera;

	//scene
	class IGameScene;

	struct TRenderScene
	{
		//skybox*	skybox;
		//std::vector<CRenderComponent*>	m_vBackgroundNodes;
		std::vector<CRenderComponent*>		m_vPlayableNodes;
		std::vector<CRenderComponent*>		m_vPostProcessNodes;
		std::vector<CRenderComponent*>		m_vHUDNodes;

		CCamera* m_pMainCamera;
		//PxVec4  v4BackBufferColor;
	};

	class CRenderManager
	{

		static CRenderManager* m_pInstance;

		CRenderManager();
		~CRenderManager();

		CAssetManager*				m_pAssetManager;
		//CCamera*						m_pCamera;
		ShaderDefinitions::SCENE_BUFFER tSceneBufferData;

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

		//std::vector<CRenderComponent*>		m_vRenderableObjects;
		std::unordered_map<IGameScene*,TRenderScene>	m_mRenderableScenes;

	public:

		static CRenderManager* GetInstance();

		void Initialize(HWND hWnd, int _windowWidth, int _windowHeight);
		void Terminate();

		void Render(IGameScene* _sceneToRender);
		void AddGameScene(IGameScene* _gameScene);

		void RegisterRenderableObject(CRenderComponent* _obj);
		void UnregisterRenderableObject(CRenderComponent* _obj);


		CMesh* FindMesh(std::string _meshName);
		Texture* FindTexture(std::wstring _textureName);

		//const CCamera* GetCamera() const { return m_pCamera; }

	private:

		void ReMap(ID3D11DeviceContext* c);
	};

}