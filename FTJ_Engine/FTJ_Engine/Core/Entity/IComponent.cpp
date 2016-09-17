#include "IComponent.h"
#include "GameObject.h"

#define OEAddComponent(gObj, T) gObj->AddComponent(T, typeid(*T).name())

namespace FTJ 
{
	IComponent::IComponent(CGameObject* _pGameObject)
	{
		m_pGameObject = _pGameObject;

		OEAddComponent(m_pGameObject, this);
	}


	IComponent::~IComponent()
	{
	}

}
