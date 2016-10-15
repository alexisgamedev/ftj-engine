/***********************************************
* Filename:  		CBaseContext.h
* Date:      		10/7/15
* Mod. Date: 		10/7/15
* Mod. Initials:	DKR
* Author:    		David Rasmussen
* Purpose:   		An abstract base class to 
					derive all contexts from
************************************************/

#ifndef CBASE_CONTEXT_H
#define CBASE_CONTEXT_H

// Include DirectX11 and link its library
#include <d3d11.h>
#pragma comment(lib, "d3d11.lib")

// Include for smart com pointers
#include <atlbase.h>

#include <vector>
using namespace std;

#include "SharedRenderStructures.h"

class CRenderComponent;
class CAssetManager;
class CLightManager;
class CRenderManager;

class CBaseContext
{

private:


protected:
	CRenderManager					*m_pRenderManager;

	// Members
	D3D11_VIEWPORT			*m_tViewport;
	ID3D11RenderTargetView	*m_pScreenRTV;
	ID3D11DepthStencilView	*m_pScreenDSV;
	ID3D11Device			*m_pDevice;
	ID3D11DeviceContext		*m_pDeferredContext;
	ID3D11Buffer			*m_pObjectConstantBuffer;
	ID3D11Buffer			*m_pSceneConstantBuffer;
	ID3D11DepthStencilState	*m_pDSState;
	ID3D11InputLayout		*m_pInputLayout;
	ID3D11VertexShader		*m_pVertexShader;
	ID3D11PixelShader		*m_pPixelShader;

	// Helper Functions
	CLightManager* GetLightManager();
	void SendRenderNode(TRenderNode* _tRenderNode);
	CAssetManager* GetAssetManager();
	FLOAT GetScreenWidth();
	FLOAT GetScreenHeight();

public:

	// Constructors
	CBaseContext();

	// Destructors
	virtual ~CBaseContext();

	// Operators

	// Accessors

	// Mutators

	// Methods
	virtual void Initialize(TInitContexInfo &_InitInfo);
	virtual void ManageBuffers(ID3D11DeviceContext* _pContext, CRenderComponent* _pComponent) = 0;
	virtual void MakeCommandList(CRenderComponent* _cRenderComponent) = 0;
	virtual void CastShadow(CRenderComponent* pMeshRender) {};
	virtual void Shutdown();
};

#endif
