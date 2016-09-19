#pragma once
#include "../Entity/IComponent.h"

#include "FTJ_ShaderDefinitions.h"

namespace FTJ
{
	using namespace ShaderDefinitions;

	class CMesh;
	class Texture;

	class CTransform;

	class CRenderComponent : public IComponent
	{
		eDepth		m_eDepth;

		CMesh*		m_pMesh = nullptr;
		Texture*	m_pTexture = nullptr;

		CTransform* m_pTransform;

	public:
		CRenderComponent(CGameObject* _gameObject, eDepth _depth);
		~CRenderComponent();

		//Rendering
		void SetMesh(std::string _meshName);
		void SetTexture(std::wstring _textureName);

		CMesh*		GetMesh() const { return m_pMesh; }
		Texture*	GetTexture() const { return m_pTexture; }
		eDepth		GetDepth() const { return m_eDepth; }

		CTransform* GetTransform() const { return m_pTransform; }
	};
}