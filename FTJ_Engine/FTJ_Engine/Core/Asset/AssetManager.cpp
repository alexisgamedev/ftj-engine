#include "AssetManager.h"
#include "../FTJ_Console.h"

#include "DDSTextureLoader.h"

#include "../Render/Mesh.h"

#include <fstream>

#define TEXTURE_PATH L"..\Assets\\Textures\\"
#define TEXTURE_PATH L"..\Assets\\Models\\"

namespace FTJ
{

	CAssetManager::CAssetManager() {}
	CAssetManager::~CAssetManager() {}

	void CAssetManager::Initialize(ID3D11Device*	_device)
	{
		m_pDevice = _device;
		std::vector<std::thread> threads;

		//LOAD OBJS - multithreaded
		{
			const char* modelNames[] = {
				"star.obj",
				"sphere.obj",
				"box.obj",
				"pilar.obj" };
	 	}

		//LOAD TEXTURES - multithreaded
	{
		const wchar_t* textureNames[] =
		{
			L"Default.dds",
			L"concrete_diff.dds",
			L"wall.dds",
			L"skybox.dds"
		};
	}

		FTJ::Console::Log("Asset Manager Initialized");
	}

	void CAssetManager::Terminate()
	{
	}

	//============ACCESORS

	CMesh* CAssetManager::GetMesh(std::string _meshName) //const
	{
		return nullptr;
	}
	Texture* CAssetManager::GetTexture(std::wstring _textureName) //const
	{
		return nullptr;
	}
}