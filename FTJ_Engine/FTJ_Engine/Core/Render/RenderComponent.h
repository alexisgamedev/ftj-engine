#pragma once
#include "../Entity/IComponent.h"

namespace FTJ
{
	class CMesh;
	class Texture;

	struct RenderData
	{
		CMesh* m_pMesh = nullptr;
		Texture* m_pTexture = nullptr;
	};

	class CRenderComponent : public IComponent
	{
		RenderData m_tRenderData;

	public:
		CRenderComponent(CGameObject* _gameObject);
		~CRenderComponent();

		virtual void Update(const float _deltaTime) override;

		//Rendering
		void SetMesh(std::string _meshName);
		void SetTexture(std::wstring _textureName);

		CMesh* GetMesh() const { return m_tRenderData.m_pMesh; }
		Texture* GetTexture() const { return m_tRenderData.m_pTexture; }
	};
}