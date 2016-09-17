#pragma once
#include <vector>

namespace FTJ
{

	class CEntityManager
	{
		friend class CGameObject;

		std::vector<CGameObject*> m_vGameObjects;

	public:
		CEntityManager();
		~CEntityManager();

		void Update(const float _deltaTime);

		void CleanEntities();
	};
}
