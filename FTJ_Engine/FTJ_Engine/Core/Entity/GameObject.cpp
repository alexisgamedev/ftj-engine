#include "GameObject.h"
#include "../Render/FTJ_RenderManager.h"

namespace FTJ
{

	CGameObject::CGameObject(std::string _meshName)
	{
		SetMesh(_meshName);
		SetTexture(L"Default.dds");

		bToDestroy = false;
	}
	CGameObject::~CGameObject()
	{
		//SetMesh(nullptr, false);
	}

	void CGameObject::Destroy()
	{
		bToDestroy = true;
	}

#pragma region RENDERING

	void CGameObject::SetMesh(std::string _meshName, bool _bShow)
	{
		m_tRenderData.bIsVisible = _bShow;

		FTJ::CMesh* _mesh = CRenderManager::GetInstance()->FindMesh(_meshName);
		if (m_tRenderData.m_pMesh == NULL && _mesh != NULL)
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
		m_tRenderData.m_pMesh = _mesh;
	}
	void CGameObject::SetTexture(std::wstring _textureName)
	{
		FTJ::Texture* _texture = CRenderManager::GetInstance()->FindTexture(_textureName);
		if (_texture)
			m_tRenderData.m_pTexture = _texture;
		else
			m_tRenderData.m_pTexture = CRenderManager::GetInstance()->FindTexture(L"Default.dds");
	}

	void CGameObject::ShowMesh()
	{
		m_tRenderData.bIsVisible = true;
	}
	void CGameObject::HideMesh()
	{
		m_tRenderData.bIsVisible = false;
	}

#pragma endregion

	//void CGameObject::AddRigidbody(btCollisionShape* _pShape, bool _bDynamic)
	//{
	//	if (_bDynamic)
	//		CPhysicsManager::GetInstance()->AddDynamicBody(m_Transform, _pShape);
	//	else
	//		CPhysicsManager::GetInstance()->AddStaticBody(m_Transform, _pShape);
	//}

	/*virtual*/ void CGameObject::Update(const float _fDeltaTime)
	{
	}

	//void CGameObject::UpdateTransformBasedOnRigidBody()
	//{
	//	if (m_pRigidbody && m_pRigidbody->isActive() && !m_pRigidbody->isStaticObject())
	//	{
	//		m_Transform = m_pRigidbody->getWorldTransform();
	//	}
	//}

	///*friend*/ bool ToDestroy(CObjectManager* _om, CGameObject* obj)
	//{
	//	return obj->bToDestroy;
	//}
}