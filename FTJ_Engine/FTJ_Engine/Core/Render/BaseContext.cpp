/***********************************************
* Filename:  		CBaseContext.cpp
* Date:      		10/7/15
* Mod. Date: 		10/7/15
* Mod. Initials:	DKR
* Author:    		David Rasmussen
* Purpose:   		An abstract base class to
derive all contexts from
************************************************/

#include "BaseContext.h"
#include "RenderManager.h"
#include "../ObjectEngine/RenderComponent.h"

CBaseContext::CBaseContext()
{

}

CBaseContext::~CBaseContext()
{
	Shutdown();
}

void CBaseContext::Shutdown()
{
	SAFE_RELEASE(m_pObjectConstantBuffer);
	SAFE_RELEASE(m_pInputLayout);
	SAFE_RELEASE(m_pVertexShader);
	SAFE_RELEASE(m_pPixelShader);
}

void CBaseContext::Initialize(TInitContexInfo &_InitInfo)
{
	m_pRenderManager = _InitInfo.pRenderer;
	// Store the device to create setup the deferred context
	m_pDevice = _InitInfo.pDevice;
	m_pDeferredContext = _InitInfo.m_pImmediateContext;
	m_pSceneConstantBuffer = _InitInfo.pVSSceneBuffer;
	m_tViewport = _InitInfo.pViewport;
	m_pScreenDSV = _InitInfo.pDSV;
	m_pScreenRTV = _InitInfo.pRTV;
	m_pDSState = _InitInfo.m_pDSState;
}

void CBaseContext::SendRenderNode(TRenderNode* _tRenderNode)
{
	m_pRenderManager->AddRenderNode(_tRenderNode);
}

CLightManager* CBaseContext::GetLightManager()
{
	return m_pRenderManager->GetLightManager();
}


CAssetManager* CBaseContext::GetAssetManager()
{
	return m_pRenderManager->GetAssetManager();
}

FLOAT CBaseContext::GetScreenWidth()
{
	return m_pRenderManager->GetWindowWidth();
}

FLOAT CBaseContext::GetScreenHeight()
{
	return m_pRenderManager->GetWindowHeight();
}
