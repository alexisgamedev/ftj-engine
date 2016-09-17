#pragma once
#include "IEntity.h"

#include <string>
#include <unordered_map>
#include <typeinfo.h>

//--------------------------------------------------------------------------------


namespace FTJ
{
	#define OEGetComponent(gObj, T) reinterpret_cast<T*>(gObj->GetComponent(typeid(T).name()))
	class IComponent;

	class CGameObject : public IEntity
	{
		friend class CEntityManager;

		bool bToDestroy;
		~CGameObject();
	protected:

		CEntityManager* m_pEntityManager;
		std::unordered_map<std::string, IComponent*> m_mComponents;

	public:
		CGameObject(CEntityManager* _em);

		void Destroy();

		//COMPONENTS
		bool AddComponent(IComponent* componentType, std::string key);
		bool RemoveComponent(std::string componentName);
		IComponent* GetComponent(std::string componentName) const;

		template <typename T>
		T* FindComponentOfType()
		{
			auto iter = components.begin();
			for (; iter != components.end(); ++iter)
			{
				T* p = dynamic_cast<T*>(iter->second);
				if (p)
					return p;
			}
			return nullptr;
		}
		//END COMPS

		virtual void Update(const float _fDeltaTime);

		//friend bool ToDestroy(CEntityManager* _om, CGameObject* obj);
	};

}