#include "AttackCommand.h"
#include "Entities\Player.h"

CAttackCommand::CAttackCommand(char _attackKey, float _duration)
{
	m_AttackKey = _attackKey;
	m_AttackDuration = _duration;
}

CAttackCommand::~CAttackCommand(){}

/*virtual*/ void CAttackCommand::Execute(CPlayer* _player) /*override*/
{
	//Build Sequence
	_player->Attack(this);
}