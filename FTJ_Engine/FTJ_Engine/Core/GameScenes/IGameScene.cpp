#include "IGameScene.h"

namespace FTJ
{

	IGameScene::IGameScene(CGame* _pGame) : 
		m_pGame(_pGame)
	{
	}

	IGameScene::~IGameScene(){}
}