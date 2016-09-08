#pragma once
#include "IEntity.h"
#include <string>

//class CObjectManager;

namespace FTJ
{
	class CMesh;
	class Texture;

	struct RenderData
	{
		CMesh* m_pMesh = nullptr;
		Texture* m_pTexture = nullptr;
		bool bIsVisible;
	};

	class CGameObject : public IEntity
	{
	protected:
		RenderData m_tRenderData;

		bool bToDestroy;
	public:
		CGameObject(std::string _meshName = "");
		~CGameObject();
		void Destroy();

		//Rendering
		void SetMesh(std::string _meshName, bool _bShow = true);
		void SetTexture(std::wstring _textureName);

		CMesh* GetMesh() const { return m_tRenderData.m_pMesh; }
		Texture* GetTexture() const { return m_tRenderData.m_pTexture; }

		void ShowMesh();
		void HideMesh();

		bool IsVisible() const { return m_tRenderData.bIsVisible; }

		//Physics
		//void AddRigidbody(btCollisionShape* _pShape, bool _bDynamic = true);
		//void UpdateTransformBasedOnRigidBody();

		//Object
		virtual void Update(const float _fDeltaTime);
		//friend bool ToDestroy(CObjectManager* _om, CGameObject* obj);
	};

}