#include "IComponent.h"
#include "GameObject.h"

#include <typeinfo.h>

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

	/*virtual*/ const char* IComponent::GetComponentType() const
	{
		return typeid(*this).name();
	}

	void IComponent::Enable()
	{
		this->isEnabled = true;
	}
	void IComponent::Disable()
	{
		this->isEnabled = false;
	}
}
