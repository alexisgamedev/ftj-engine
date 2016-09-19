#pragma once
#include <string>

namespace FTJ
{
	class CGameObject;

	class IComponent
	{
	protected:
		CGameObject* m_pGameObject;
		bool isEnabled;

	public:
		IComponent(CGameObject* _pGameObject);
		virtual ~IComponent();

		virtual void Update(const float _deltaTime) = 0;

		virtual const char* GetComponentType() const;

		void Enable();
		void Disable();

		bool IsEnabled() { return isEnabled; }

		CGameObject* GetGameObject() const { return m_pGameObject; }
	};

}