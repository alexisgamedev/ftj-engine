#pragma once
#include <vector>

namespace FTJ
{

	class CEntityManager
	{
		friend class CGameObject;

		int lastDestroyedIndex = -1;
		std::vector<CGameObject*> m_vGameObjects;

	public:
		CEntityManager();
		~CEntityManager();

		void Update(const float _deltaTime);
		void DestroyGameObjects();

		CGameObject* Create_EmptyGameObject();
		CGameObject* Create_CameraGameObject();

	};
}
