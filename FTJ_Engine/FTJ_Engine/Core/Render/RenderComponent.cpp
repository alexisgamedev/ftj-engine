#include "RenderComponent.h"
#include "FTJ_RenderManager.h"

namespace FTJ
{

	CRenderComponent::CRenderComponent(CGameObject* _gameObject, CRenderManager* _rm, eDepth _depth) : 
		IComponent(_gameObject),
		m_eDepth(_depth)
	{
		SetTexture(L"Default.dds");
	}


	CRenderComponent::~CRenderComponent()
	{
	}

	void CRenderComponent::SetTexture(std::wstring _textureName)
	{
		FTJ::Texture* _texture = CRenderManager::GetInstance()->FindTexture(_textureName);
		if (_texture)
			m_pTexture = _texture;
		else
			m_pTexture = CRenderManager::GetInstance()->FindTexture(L"Default.dds");
	}
}