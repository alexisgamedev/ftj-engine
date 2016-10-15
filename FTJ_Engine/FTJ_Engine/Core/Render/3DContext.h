/***********************************************
* Filename:  		3DContext.h
* Date:      		10/7/15
* Mod. Date: 		10/7/15
* Mod. Initials:	DKR
* Author:    		David Rasmussen
* Purpose:   		A render context to render
					3D objects
************************************************/

#ifndef C3D_CONTEXT_H
#define C3D_CONTEXT_H

#include "BaseContext.h"

class CRenderComponent;

class C3DContext : public CBaseContext
{

private:

	// Members
	ID3D11BlendState*		m_pBlendState;
	ID3D11Buffer*			m_pPSObjectCB;
	ID3D11Buffer*			m_pPSLightInfoCB;
	ID3D11Buffer*			m_pPSDirectionalLightsCB;
	ID3D11Buffer*			m_pPSPointLightsCB;
	ID3D11Buffer*			m_pPSSpotLightsCB;
	
	// Helper Functions 


public:
	virtual void CastShadow(CRenderComponent* pMeshRender) override;

	// Constructors
	C3DContext();

	// Destructors
	virtual ~C3DContext();

	// Operators

	// Accessors

	// Mutators

	// Methods
	virtual void Initialize(TInitContexInfo &_InitInfo) override;
	virtual void ManageBuffers(ID3D11DeviceContext* _pContext, CRenderComponent* _pComponent) override;
	virtual void MakeCommandList(CRenderComponent* _cRenderComponent) override;
	virtual void Shutdown() override;
};

#endif