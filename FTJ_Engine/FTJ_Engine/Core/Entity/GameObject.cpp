#include "GameObject.h"
#include "../Render/FTJ_RenderManager.h"
#include "EntityManager.h"
#include "IComponent.h"

namespace FTJ
{
	CGameObject::CGameObject(CEntityManager* _em)
	{
		m_pEntityManager = _em;

		bToDestroy = false;
	}
	CGameObject::~CGameObject()
	{
		//delete all components
		auto iter = m_mComponents.begin();
		for (; iter != m_mComponents.end(); ++iter)
			delete iter->second;
		m_mComponents.clear();

		//behaviors.clear();
		//transform = nullptr;
	}

	void CGameObject::Destroy()
	{
		bToDestroy = true;
	}

	/*virtual*/ void CGameObject::Update(const float _fDeltaTime)
	{

	}

	//COMPONENTS
	bool CGameObject::AddComponent(IComponent* component, std::string key)
	{
		if (component == nullptr)
			return false;

		//Behavior* beh = dynamic_cast<Behavior*>(component);
		//if (beh)
		//{//is a behavior
		//	behaviors.push_back(beh);
		//}

		m_mComponents[key] = component;
		return true;
	}
	bool CGameObject::RemoveComponent(std::string componentName)
	{
		auto iter = m_mComponents.find(componentName);
		if (iter == m_mComponents.end())
			return false;

		m_mComponents.erase(iter);
		//Behavior* beh = dynamic_cast<Behavior*>(iter->second);
		//if (beh)
		//{
		//	//remove from behavior list too
		//	for (auto behIter = behaviors.begin(); behIter != behaviors.end(); ++behIter)
		//	{
		//		if (*behIter == beh)
		//		{
		//			behaviors.erase(behIter);
		//			break;
		//		}
		//	}
		//}

		return true;
	}
	IComponent* CGameObject::GetComponent(std::string componentName) const
	{
		auto iter = m_mComponents.find(componentName);
		if (iter == m_mComponents.end())
			return nullptr;

		IComponent* comp = iter->second;
		return comp;
	}
}