#pragma once

#include <d3d11.h>
#include <DirectXMath.h>

#include <thread>
#include <mutex>

#include <unordered_map>
#include <string>

using namespace DirectX;
using namespace std;

typedef unsigned int uint;

#ifndef MeshVertex
typedef struct MeshVertex
{
	XMFLOAT3 pos;
	XMFLOAT3 uv;
	XMFLOAT3 normal;
}MeshVertex;
#endif

class CMesh
{
	uint			*indices;
	MeshVertex		*vertices;

	uint			 indexCount;
	ID3D11Buffer*	vertexbuffer;
	ID3D11Buffer*	indexBuffer;
public:

	CMesh(const char *path, ID3D11Device *device);
	~CMesh();

	void Draw(ID3D11DeviceContext *context);
	void DrawMultiple(ID3D11DeviceContext *context, int amount);
};

class Texture {
public:
	ID3D11ShaderResourceView* m_pSRV = NULL;
};

struct ThreadMeshData
{
	//CMesh**			mesh;
	const char*		path;
	ID3D11Device*	device;

	std::mutex *mutex;

	std::unordered_map<std::string, CMesh*>* vMeshes;
};
struct ThreadTextureData
{
	//CMesh**			mesh;
	const wchar_t*		path;
	ID3D11Device*	device;

	std::mutex *mutex;

	std::unordered_map<std::wstring, Texture>* vTextures;
};

void LoadMesh(ThreadMeshData *data);


class CAssetManager
{
	ID3D11Device*	m_pDevice;
	std::mutex		m_Mutex;

	std::unordered_map<std::string, CMesh*> m_vMeshes;
	std::unordered_map<std::wstring, Texture> m_vTextures;

public:
	~CAssetManager();
	CAssetManager();

	void Initialize(ID3D11Device*	_device);
	void Terminate();

	CMesh* GetMesh(std::string _meshName);// const;
	Texture* GetTexture(std::wstring _textureName);// const;

private:
};

