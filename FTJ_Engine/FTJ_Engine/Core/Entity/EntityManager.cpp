#include "EntityManager.h"
#include "GameObject.h"

namespace FTJ
{

	CEntityManager::CEntityManager()
	{
	}

	CEntityManager::~CEntityManager()
	{
	}

	void CEntityManager::Update(const float _deltaTime)
	{
		int nObjects = m_vGameObjects.size();
		for (size_t i = 0; i < nObjects; i++)
		{
			m_vGameObjects[i]->Update(_deltaTime);
		}
	}

	void CEntityManager::CleanEntities()
	{
		//int nObjects = m_vGameObjects.size();
		//for (size_t i = 0; i < nObjects; i++)
		//{
		//	if (m_vGameObjects[i]->bToDestroy)
		//	{
		//		delete m_vGameObjects[i];
		//		m_vGameObjects[i] = NULL;
		//	}
		//}
	}

}