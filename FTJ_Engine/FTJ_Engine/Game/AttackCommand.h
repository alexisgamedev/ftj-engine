#pragma once
#include "../Core/Input/Command.h"

using namespace FTJ;

class CPlayer;

class CAttackCommand : public FTJ::ICommand
{
	char m_AttackKey;
	float m_AttackDuration;
public:
	CAttackCommand(char _attackKey, float _attackDuration = 1.f);
	~CAttackCommand();

	virtual void Execute(CPlayer* _player) override;

	float GetAttackDuration()const { return m_AttackDuration; }
	char GetAttackKey()const { return m_AttackKey; }

};

