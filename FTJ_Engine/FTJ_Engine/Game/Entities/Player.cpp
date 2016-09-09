#include "Player.h"
#include "../../Core/Events/Event.h"
#include "../../Core/FTJ_Console.h"

CPlayer::CPlayer() : CListener(this)
{
}


CPlayer::~CPlayer()
{
}

/*virtual*/ void CPlayer::HandleEvent(const CEvent* pEvent) /*override*/
{
	//if (pEvent->GetEventID() == "SPACEBAR_PRESS")
	{
		std::string msg = "Event Triggered : ";
		msg += pEvent->GetEventID();

		Console::Log(msg.c_str());
	}
}