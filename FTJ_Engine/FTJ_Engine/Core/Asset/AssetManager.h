#pragma once

#include <d3d11.h>
#include <DirectXMath.h>

#include <thread>
#include <mutex>

#include <unordered_map>
#include <string>

using namespace DirectX;
using namespace std;

namespace FTJ
{

	typedef unsigned int uint;

	class CMesh;

	class Texture {
	public:
		ID3D11ShaderResourceView* m_pSRV = NULL;
	};

	class CAssetManager
	{
		ID3D11Device*	m_pDevice;

	public:
		~CAssetManager();
		CAssetManager();

		void Initialize(ID3D11Device*	_device);
		void Terminate();

		CMesh* GetMesh(std::string _meshName);
		Texture* GetTexture(std::wstring _textureName);

	private:
	};

}