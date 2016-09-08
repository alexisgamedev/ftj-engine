#pragma once

#include <d3d11.h>
#include <DirectXMath.h>

#include <vector>

using namespace DirectX;
using namespace std;

namespace FTJ
{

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

		ID3D11Buffer*	vertexbuffer;
		ID3D11Buffer*	indexBuffer;

		CMesh() = default;
	public:
		vector<uint>		indices;
		vector<MeshVertex>	vertices;

		static CMesh* LoadMeshFromOBJ(const char *path, ID3D11Device *device);
		~CMesh();

		void Draw(ID3D11DeviceContext *context);
	};
}