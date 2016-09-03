#include "AssetManager.h"
#include "DDSTextureLoader.h"

#include <fstream>
#include <vector>

#define LOADMESH_BINARY 0

//==================3D MESH LOADING

bool LoadOBJ(const char* path,
	std::vector<MeshVertex> & vertices)
{
	std::vector< unsigned int > uvIndices, normalIndices;
	std::vector<XMFLOAT3> temp_vertices;
	std::vector<XMFLOAT3> temp_uvs;
	std::vector<XMFLOAT3> temp_normals;

	std::string filePath = "Assets\\Models\\";
	filePath += path;

	FILE *file;
	fopen_s(&file, filePath.c_str(), "r");
	if (file == NULL) {
		printf("Fail: to open the file !\n");
		return false;
	}

	while (true)
	{
		char lineHeader[128];
		// read the first word of the line
		int res = fscanf_s(file, "%s", lineHeader, 128);
		if (res == EOF)
			break; // EOF = End Of File. Quit the loop.

				   // else : parse lineHeader
		if (strcmp(lineHeader, "v") == 0)
		{
			XMFLOAT3 pos;
			fscanf_s(file, "%f %f %f\n",
				&pos.x, &pos.y, &pos.z);
			temp_vertices.push_back(pos);
		}
		else if (strcmp(lineHeader, "vt") == 0) {
			XMFLOAT3 uv;
			uv.z = 1;
			fscanf_s(file, "%f %f\n", &uv.x, &uv.y);
			temp_uvs.push_back(uv);
		}
		else if (strcmp(lineHeader, "vn") == 0) {
			XMFLOAT3 normal;
			fscanf_s(file, "%f %f %f\n", &normal.x, &normal.y, &normal.z);
			temp_normals.push_back(normal);
		}
		else if (strcmp(lineHeader, "f") == 0) {
			std::string vertex1, vertex2, vertex3;
			unsigned int vertexIndex[3], uvIndex[3], normalIndex[3];
			int matches = fscanf_s(file, "%d/%d/%d %d/%d/%d %d/%d/%d\n",
				&vertexIndex[0], &uvIndex[0], &normalIndex[0],
				&vertexIndex[1], &uvIndex[1], &normalIndex[1],
				&vertexIndex[2], &uvIndex[2], &normalIndex[2]);
			if (matches != 9) {
				printf("File can't be read by our simple parser : ( Try exporting with other options\n");
				return false;
			}

			MeshVertex vert;
			vert.pos = temp_vertices[vertexIndex[0] - 1];
			vert.uv = temp_uvs[uvIndex[0] - 1];
			vert.normal = temp_normals[normalIndex[0] - 1];
			vertices.push_back(vert);

			vert.pos = temp_vertices[vertexIndex[1] - 1];
			vert.uv = temp_uvs[uvIndex[1] - 1];
			vert.normal = temp_normals[normalIndex[1] - 1];
			vertices.push_back(vert);

			vert.pos = temp_vertices[vertexIndex[2] - 1];
			vert.uv = temp_uvs[uvIndex[2] - 1];
			vert.normal = temp_normals[normalIndex[2] - 1];
			vertices.push_back(vert);
		}

	}
	return true;
}

int LoadBIN(const char* path,
	std::vector<MeshVertex> & vertices)
{
	return 1;
}

void SaveBIN(CMesh* _mesh)
{

}

bool  HandleMeshLoad(const char* path,
	std::vector<MeshVertex> & vertices)
{
	int result;

#if LOADMESH_BINARY
	result = LoadBIN(path, vertices);
#else
	result = LoadOBJ(path, vertices);
#endif

	return result;
}

CMesh::CMesh(const char *path, ID3D11Device *device)
{
	std::vector< MeshVertex > temp_vertices;
	std::vector< uint > vertexIndices;

	//LOAD MODEL
	bool result = HandleMeshLoad(path, temp_vertices);

	D3D11_BUFFER_DESC bufferDesc;
	memset(&bufferDesc, 0, sizeof(D3D11_BUFFER_DESC));
	bufferDesc.Usage = D3D11_USAGE::D3D11_USAGE_IMMUTABLE;
	bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bufferDesc.CPUAccessFlags = NULL;
	bufferDesc.ByteWidth = sizeof(MeshVertex) * temp_vertices.size();
	bufferDesc.StructureByteStride = sizeof(MeshVertex);

	vertices = temp_vertices.data(); 
	int nVertices = temp_vertices.size();
	//vertices = new MeshVertex[nVertices];
	for (size_t i = 0; i < nVertices; i++)
	{
		//vertices[i] = temp_vertices[i];
		vertexIndices.push_back(i);
	}

	// TODO: PART 2 STEP 3d
	D3D11_SUBRESOURCE_DATA pInitial;
	memset(&pInitial, 0, sizeof(D3D11_SUBRESOURCE_DATA));
	pInitial.pSysMem = (const void*)vertices;
	pInitial.SysMemPitch = sizeof(MeshVertex);
	pInitial.SysMemSlicePitch = 1;

	int strides = sizeof(MeshVertex);
	int offsets = 0;
	HRESULT hr = device->CreateBuffer(&bufferDesc, &pInitial, &vertexbuffer);

	//INDEX BUFFER
	indexCount = vertexIndices.size();
	indices = new unsigned int[indexCount];
	for (size_t i = 0; i < indexCount; i++)
		indices[i] = vertexIndices[i];

	memset(&bufferDesc, 0, sizeof(D3D11_BUFFER_DESC));
	bufferDesc.Usage = D3D11_USAGE::D3D11_USAGE_DEFAULT;
	bufferDesc.ByteWidth = sizeof(uint) * indexCount;
	bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

	memset(&pInitial, 0, sizeof(D3D11_SUBRESOURCE_DATA));
	pInitial.pSysMem = indices;
	pInitial.SysMemPitch = 0;
	pInitial.SysMemSlicePitch = 0;

	hr = device->CreateBuffer(&bufferDesc, &pInitial, &indexBuffer);
}
CMesh::~CMesh()
{
	indexBuffer->Release();
	vertexbuffer->Release();

	delete[]indices;
	delete[]vertices;
}

void CMesh::Draw(ID3D11DeviceContext *context)
{
	uint strides = sizeof(MeshVertex);
	uint offset = 0;
	context->IASetIndexBuffer(indexBuffer, DXGI_FORMAT_R32_UINT, 0);
	context->IASetVertexBuffers(0, 1, &vertexbuffer, &strides, &offset);

	context->DrawIndexed(indexCount, 0, 0);
}
void CMesh::DrawMultiple(ID3D11DeviceContext *context, int amount)
{
	uint strides = sizeof(MeshVertex);
	uint offset = 0;
	context->IASetIndexBuffer(indexBuffer, DXGI_FORMAT_R32_UINT, 0);
	context->IASetVertexBuffers(0, 1, &vertexbuffer, &strides, &offset);

	// TODO: PART 2 STEP 10
	context->DrawIndexedInstanced(indexCount, amount, 0, 0, 0);
}

//-=========== END MESH

CAssetManager::CAssetManager() {}
CAssetManager::~CAssetManager() {}

void  LoadMesh(ThreadMeshData *data)
{
	data->mutex->lock();
	//ctor calls LoadOBJ
	//(*data->mesh) = new CMesh(data->path, data->device);
	(*data->vMeshes)[data->path] = new CMesh(data->path, data->device);
	//(*data->counter)--;
	data->mutex->unlock();
	//data->cv->notify_all();
}
void LoadTexture(ThreadTextureData *data)
{
	data->mutex->lock();
	std::wstring filePath = L"Assets\\Textures\\";
	filePath += data->path;

	Texture pTexture;
	HRESULT hr = CreateDDSTextureFromFile(data->device, filePath.c_str(), NULL, &pTexture.m_pSRV);
	(*data->vTextures)[data->path] = pTexture;

	data->mutex->unlock();
}

void CAssetManager::Initialize(ID3D11Device*	_device)
{
	m_pDevice = _device;
	std::vector<std::thread> threads;

	//LOAD OBJS - multithreaded
	{
		const char* modelNames[] = {
			"plane.obj",
			"sphere.obj",
			"box.obj",
			"star.obj",
			"pilar.obj" };

		std::vector<ThreadMeshData> threadData;
		uint meshAmount = sizeof(modelNames) / 4;
		threadData.resize(meshAmount);

		for (uint i = 0; i < meshAmount; i++)
		{
			threadData[i].path = modelNames[i];
			threadData[i].vMeshes = &m_vMeshes;
			threadData[i].device = m_pDevice;
			threadData[i].mutex = &m_Mutex;
			threads.push_back(std::thread(LoadMesh, &threadData[i]));
		}

		for (uint i = 0; i < meshAmount; i++)
			threads[i].join();
		threads.clear();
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

		std::vector<ThreadTextureData> threadTextureData;
		uint textureAmount = sizeof(textureNames) / 4;
		threadTextureData.resize(textureAmount);

		for (uint i = 0; i < textureAmount; i++)
		{
			threadTextureData[i].path = textureNames[i];
			threadTextureData[i].vTextures = &m_vTextures;
			threadTextureData[i].device = m_pDevice;
			threadTextureData[i].mutex = &m_Mutex;
			threads.push_back(std::thread(LoadTexture, &threadTextureData[i]));
		}

		for (uint i = 0; i < textureAmount; i++)
			threads[i].join();
	}
}

void CAssetManager::Terminate()
{
	{
		auto iter = m_vMeshes.begin();
		for (; iter != m_vMeshes.end(); ++iter)
		{
			delete iter->second;
			iter->second = nullptr;
		}
		m_vMeshes.clear();
	}

	{
		auto iter = m_vTextures.begin();
		for (; iter != m_vTextures.end(); ++iter)
		{
			iter->second.m_pSRV->Release();
			iter->second.m_pSRV = nullptr;
		}
		m_vTextures.clear();
	}
}

//============ACCESORS

CMesh* CAssetManager::GetMesh(std::string _meshName) //const
{
	if (m_vMeshes.find(_meshName) == m_vMeshes.end()) {
		//Log("Could not find model: " + _modelName);
		return nullptr;
	}

	return m_vMeshes[_meshName];
}
Texture* CAssetManager::GetTexture(std::wstring _textureName) //const
{
	if (m_vTextures.find(_textureName) == m_vTextures.end()) {
		//Log("Could not find model: " + _modelName);
		return nullptr;
	}
	return &m_vTextures[_textureName];
}