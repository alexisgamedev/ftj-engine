#pragma once
#include "../../Core/Entity/GameObject.h"
#include "../../Core/Events/Listener.h"

#include <queue>
//#include <vector>
#include <string>

using namespace FTJ;

class CAttackCommand;

class CPlayer : public FTJ::CGameObject, public FTJ::CListener
{
	float attackTimer;
	std::queue<CAttackCommand*> m_AttackSequence;
	//std::vector<CAttackCommand*> m_AttackSequence;

	std::string comboString;

public:
	CPlayer();
	~CPlayer();

	virtual void	HandleEvent(const CEvent* pEvent) override;

	virtual void	Update(const float _fDeltaTime) override;

	void Attack(CAttackCommand* _command);
};

