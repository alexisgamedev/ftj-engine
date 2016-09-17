#include "Player.h"
#include "../../Core/Events/Event.h"
#include "../../Core/Input/InputManager.h"

#include "../../Core/FTJ_Console.h"

#include "../AttackCommand.h"

//char* AttackNames[] = { "PUNCH","KICK","ROLL"};

char* Combos[] = { "JJJ", "KKL", "JKLL", "JKLJKK" };
char* ComboNames[] = { "UPPER_CUT!", "WHEEL_KICK!", "KIKOKEN!!", "HADOKEN!!!" };

CPlayer::CPlayer() : CListener(this)
{
	attackTimer = 0.f;
}


CPlayer::~CPlayer()
{
}

/*virtual*/ void CPlayer::HandleEvent(const CEvent* pEvent) /*override*/
{
	//if (pEvent->GetEventID() == "SPACEBAR_PRESS")
	//{
	//	std::string msg = "Event Triggered : ";
	//	msg += pEvent->GetEventID();

	//	Console::Log(msg.c_str());
	//}
}

/*virtual*/ void CPlayer::Update(const float _fDeltaTime) /*override*/
{
	if (m_AttackSequence.size() > 0)
	{
		attackTimer += _fDeltaTime;
		CAttackCommand* first = m_AttackSequence.front();

		if (attackTimer >= first->GetAttackDuration())
		{
			attackTimer = 0.f;
			m_AttackSequence.pop();
		}

	}
}

void CPlayer::Attack(CAttackCommand* _command)
{
	//Add new attack command
	m_AttackSequence.push(_command);

	//build string
	comboString.clear();

	auto iter = m_AttackSequence._Get_container().begin();
	auto end = m_AttackSequence._Get_container().end();
	for ( ; iter != end ; ++iter)
	{
		comboString += (*iter)->GetAttackKey();
	}
	Console::Log(comboString.c_str());

	//check for combo
	for (size_t i = 0; i < 4; i++)
	{
		if (comboString == Combos[i])
		{
			Console::Log(ComboNames[i]);
			while (! m_AttackSequence.empty())
				m_AttackSequence.pop();
			return;
		}
	}

	return;

	//else, print regular attack
	if (_command->GetAttackKey() == 'J')
		Console::Log("PUNCH");
	else if (_command->GetAttackKey() == 'K')
		Console::Log("KICK");
	else
		Console::Log("JUMP");
}