
#pragma once

class CPlayer;

namespace FTJ
{

	class ICommand
	{
	public:
		virtual ~ICommand() {}
		virtual void Execute(CPlayer* _player) = 0;
	};
}