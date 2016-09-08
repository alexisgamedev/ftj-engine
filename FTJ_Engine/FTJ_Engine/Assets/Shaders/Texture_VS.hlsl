#pragma pack_matrix(row_major)

struct INPUT_VERTEX
{
	float3 coordinate : POSITION;
	float3 uv : UV;
	float3 normal : NORMAL;
};

struct OUTPUT_VERTEX
{
	float4 uvw : UV;
	float4 normal : NORMAL;
	float4 posW : POSITION;
	float4 projectedCoordinate : SV_POSITION;
};

cbuffer THIS_IS_VRAM : register(b0)
{
	float4x4 worldMatrices[2];
};

cbuffer THIS_IS_INVRAM : register(b1)
{
	float4x4 viewMatrix;
	float4x4 projMatrix;
	float4x4 worldMatrix;
};

OUTPUT_VERTEX main(INPUT_VERTEX fromVertexBuffer, unsigned int id : SV_INSTANCEID)
{
	OUTPUT_VERTEX sendToRasterizer = (OUTPUT_VERTEX)0;
	sendToRasterizer.uvw = float4(fromVertexBuffer.uv, 1);
	sendToRasterizer.normal = mul(float4(fromVertexBuffer.normal,0), worldMatrix);

	float4 newPos = float4(fromVertexBuffer.coordinate, 1);
	newPos = mul(newPos, worldMatrix);
	sendToRasterizer.posW = newPos;

	newPos = mul(newPos, viewMatrix);
	newPos = mul(newPos, projMatrix);
	sendToRasterizer.projectedCoordinate = newPos;

	return sendToRasterizer;
}