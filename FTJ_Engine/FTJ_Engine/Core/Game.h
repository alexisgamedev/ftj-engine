#pragma once

#pragma region DEFINITIONS

#define BACKBUFFER_WIDTH	800
#define BACKBUFFER_HEIGHT	600

#include <vector>

#include "Time\XTime.h"

#include <d3d11.h>
#include <DirectXMath.h>
#pragma comment(lib,"d3d11.lib")

using namespace DirectX;
using namespace std;

#define MOVE_SENSITIVITY 600.0f
#define MOUSE_SENSITIVITY 1200

#pragma endregion

#include "Render\FTJ_RenderManager.h"
#include "Events\EventManager.h"
#include "Input\InputManager.h"

#include "../Game/Entities/Player.h"
#include "../Game/AttackCommand.h"

#include "Entity\EntityManager.h"

class CGame
{
	HINSTANCE			application;
	WNDPROC				appWndProc;
	HWND				window;

	FTJ::CInputManager*		m_pInputManager;
	FTJ::CEventManager*		m_pEventManager;
	FTJ::CRenderManager*	m_pRenderManager;

	FTJ::CEntityManager		m_EntityManager;

	CPlayer *m_pPlayer;
	CAttackCommand* attackCommands[3];

	XTime*				xTime;

	float direc = 900.f;
	float sdirec = 600.f;

	//CAMERA
	XMMATRIX viewT, viewRot;
	float angleY = -0.314f;
	float angleX = 0.f;

public:

	CGame(HINSTANCE hinst, WNDPROC proc);
	bool Run();
	bool ShutDown();
};

