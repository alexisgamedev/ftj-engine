#include "RenderComponent.h"
#include "FTJ_RenderManager.h"

namespace FTJ
{

	CRenderComponent::CRenderComponent(CGameObject* _gameObject, eDepth _depth) : 
		IComponent(_gameObject),
		m_eDepth(_depth)
	{
		//SetMesh("");
		SetTexture(L"Default.dds");
	}


	CRenderComponent::~CRenderComponent()
	{
	}

	void CRenderComponent::SetMesh(std::string _meshName)
	{
		FTJ::CMesh* _mesh = CRenderManager::GetInstance()->FindMesh(_meshName);
		if (m_pMesh == NULL && _mesh != NULL)
		{
			//register for the 1st time in Render Array
			CRenderManager::GetInstance()->RegisterRenderableObject(this);
		}
		else
		{
			//if newMesh == NULL, remove from Render Array
			if (_mesh == NULL)
				CRenderManager::GetInstance()->UnregisterRenderableObject(this);
		}
		m_pMesh = _mesh;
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