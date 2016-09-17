#pragma once
#include "../../Core/Entity/GameObject.h"
#include "../../Core/Events/Listener.h"


class FTJ::CEntityManager;

using namespace FTJ;
class CAttackCommand;

class CPlayer : public FTJ::CListener
{
	//Por Hacer: 
	//declarar variables importantes para la implementacion de Combos
	//-Se recomienda usa una cola

public:
	CPlayer();
	~CPlayer();

	virtual void	HandleEvent(const CEvent* pEvent) override;

	virtual void	Update(const float _fDeltaTime);

	void Attack(CAttackCommand* _command);
};

