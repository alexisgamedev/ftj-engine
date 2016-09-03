#pragma once
#include "../Entity/IEntity.h"

using namespace DirectX;

struct SCENE_BUFFER
{
	XMMATRIX viewMatrix;
	XMMATRIX projMatrix;
	XMMATRIX worldMatrix;
};

class CCamera : public FTJ::IEntity
{
	SCENE_BUFFER m_MVP;

public:
	CCamera();
	~CCamera();

	void CalculateMVP(XMMATRIX& _rotation, XMMATRIX& _translation);
	void CalculateMVP();

	SCENE_BUFFER* GetSceneBuffer() { return &m_MVP; }
};

