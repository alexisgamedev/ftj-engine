#include "SpriteRenderer.h"

namespace FTJ
{

	CSpriteRenderer::CSpriteRenderer(CGameObject* _gameObject, CRenderManager* _rm, eDepth _depth)
		: CRenderComponent(_gameObject,_rm, _depth)
	{
	}


	CSpriteRenderer::~CSpriteRenderer()
	{
	}

}