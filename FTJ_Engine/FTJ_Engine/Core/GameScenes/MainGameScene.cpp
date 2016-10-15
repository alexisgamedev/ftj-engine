#include "MainGameScene.h"

namespace FTJ
{

	CMainGameScene::CMainGameScene(CGame* _pGame) : IGameScene(_pGame)
	{
	}
	CMainGameScene::~CMainGameScene()
	{
	}

	/*virtual*/ void CMainGameScene::OnScene_Enter() //override
	{
		//create objects
	}
	/*virtual*/ void CMainGameScene::OnScene_Update(const float _deltaTime) //override
	{
		m_EntityManager.Update(_deltaTime);
	}
	/*virtual*/ void CMainGameScene::OnScene_Exit() //override
	{

	}
}