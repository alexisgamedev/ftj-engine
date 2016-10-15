/***********************************************
* Filename:  		2DContext.h
* Date:      		10/7/15
* Mod. Date: 		10/7/15
* Mod. Initials:	DKR
* Author:    		David Rasmussen
* Purpose:   		A render context to render
					2D objects
************************************************/

#ifndef C2D_CONTEXT_H
#define C2D_CONTEXT_H

#include "BaseContext.h"
#include "../UI/ToolKit/SpriteFont.h"
#include "../UI/ToolKit/SpriteBatch.h"
using namespace DirectX;

class TextRenderer;
class SpriteRenderer;

class C2DContext : public CBaseContext
{

private:
	ID3D11BlendState*		m_pBlendState;
	// Members
	ID3D11GeometryShader*	m_pGeometryShader;
	ID3D11Buffer*			m_pHUDConstantBuffer;
	ID3D11DeviceContext*	m_pBatchContext;

	SpriteBatch						*m_pBatch;

	// Helper Functions 
	void RenderText(TextRenderer* _info);

public:
	// Constructors
	C2DContext();

	// Destructors
	virtual ~C2DContext() ;

	// Operators

	// Accessors

	// Mutators

	// Override Methods
	virtual void Initialize(TInitContexInfo &_InitInfo) override;
	virtual void ManageBuffers(ID3D11DeviceContext* _pContext = nullptr, CRenderComponent* _pComponent = nullptr) override;
	virtual void MakeCommandList(CRenderComponent* _cRenderComponent) override;
	virtual void Shutdown() override;

	// Personal Methods
	void BeginRender();
	void Render(CRenderComponent* _pComponent);
	void EndRender();

	void SetUpBatch(ID3D11DeviceContext *pContext);
};

#endif
