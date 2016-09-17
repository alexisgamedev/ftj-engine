#pragma once
//************************************************************
//************ INCLUDES & DEFINES ****************************
//************************************************************
#include <time.h>

#include "Main.h"
#include "FTJ_Console.h"

#include "Render\RenderComponent.h"


using namespace FTJ;

Game::Game(HINSTANCE hinst, WNDPROC proc) 
{
	xTime = new XTime();

	CInputManager::CreateInstance();

#pragma region WINDOW_INIT
	// ****************** BEGIN WARNING ***********************// 
	application = hinst;
	appWndProc = proc;

	WNDCLASSEX  wndClass;
	ZeroMemory(&wndClass, sizeof(wndClass));
	wndClass.cbSize = sizeof(WNDCLASSEX);
	wndClass.lpfnWndProc = appWndProc;
	wndClass.lpszClassName = L"DirectXApplication";
	wndClass.hInstance = application;
	wndClass.hCursor = LoadCursor(NULL, IDC_ARROW);
	wndClass.hbrBackground = (HBRUSH)(COLOR_WINDOWFRAME);
	//wndClass.hIcon			= LoadIcon(GetModuleHandle(NULL), MAKEINTRESOURCE(IDI_FSICON));
	RegisterClassEx(&wndClass);

	RECT window_size = { 0, 0, BACKBUFFER_WIDTH, BACKBUFFER_HEIGHT };
	AdjustWindowRect(&window_size, WS_OVERLAPPEDWINDOW, false);

	window = CreateWindow(L"DirectXApplication", L"", WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX),
		CW_USEDEFAULT, CW_USEDEFAULT, window_size.right - window_size.left, window_size.bottom - window_size.top,
		NULL, NULL, application, this);

	ShowWindow(window, SW_SHOW);
	//********************* END WARNING ************************//
#pragma endregion

	FTJ::Console::CreateConsoleWindow();

	m_pRenderManager = CRenderManager::GetInstance();
	m_pRenderManager->Initialize(window, BACKBUFFER_WIDTH, BACKBUFFER_HEIGHT);

	m_pEventManager = CEventManager::GetInstance();
	m_pEventManager->Initialize();

	m_pInputManager = CInputManager::GetInstance();
	//m_pInputManager->EnableAnyKeyTracking();

	m_pInputManager->ActivateKey('J');
	m_pInputManager->ActivateKey('K');
	m_pInputManager->ActivateKey('L');

	//m_pInputManager->ActivateKey(' ');
	//m_pInputManager->BindKeyDownEvent(' ', "SPACEBAR_DOWN");
	//m_pInputManager->BindKeyReleaseEvent(' ', "SPACEBAR_RELEASE");

	m_pPlayer = new CPlayer(&m_EntityManager);

	attackCommands[0] = new CAttackCommand('J');
	attackCommands[1] = new CAttackCommand('K');
	attackCommands[2] = new CAttackCommand('L');

	CGameObject* objeto = new CGameObject(&m_EntityManager);
}

//************************************************************
//************ EXECUTION *************************************
//************************************************************

bool Game::Run()
{
	xTime->Signal();
	float dt = (float)xTime->Delta();

	static DWORD frameCount = 0;
	frameCount++;
	static DWORD framesPast = frameCount;
	static DWORD prevCount = GetTickCount();
	if (GetTickCount() - prevCount > 1000)
	{
		char buffer[256];
		sprintf_s(buffer, "FTJ Engine | FPS - %d", frameCount - framesPast);
		SetWindowTextA(window, buffer);
		framesPast = frameCount;
		prevCount = GetTickCount();
	}

	m_pEventManager->Update();

	if (CInputManager::GetInstance()->GetKeyPress('J'))
		attackCommands[0]->Execute(m_pPlayer);
	if (CInputManager::GetInstance()->GetKeyPress('K'))
		attackCommands[1]->Execute(m_pPlayer);
	if (CInputManager::GetInstance()->GetKeyPress('L'))
		attackCommands[2]->Execute(m_pPlayer);

	m_EntityManager.Update(dt);

	m_pRenderManager->Render();

	m_pInputManager->UpdateKeyStates(dt);
	return true;
}

//************************************************************
//************ DESTRUCTION ***********************************
//************************************************************

bool Game::ShutDown()
{
	delete m_pPlayer;

	CInputManager::DestroyInstance();
	CEventManager::GetInstance()->Terminate();

	FTJ::Console::DestroyConsole();

	delete xTime;

	UnregisterClass(L"DirectXApplication", application);
	return true;
}

//************************************************************
//************ WINDOWS RELATED *******************************
//************************************************************

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nCmdShow);
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wparam, LPARAM lparam);

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, LPTSTR, int)
{
	srand(unsigned int(time(0)));
	Game myApp(hInstance, (WNDPROC)WndProc);
	MSG msg; ZeroMemory(&msg, sizeof(msg));


	//LOOP
	while (msg.message != WM_QUIT && myApp.Run())
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}
	myApp.ShutDown();
	return 0;
}
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	if (GetAsyncKeyState(VK_ESCAPE))
		message = WM_DESTROY;
	switch (message)
	{
	case WM_CREATE:
		break;

	case (WM_DESTROY) : { PostQuitMessage(0); }
						break;
	default:
			CInputManager::GetInstance()->HandleWindowMessages(message, wParam, lParam);
		break;
	}
	return DefWindowProc(hWnd, message, wParam, lParam);
}
//********************* END WINDOWS ************************//