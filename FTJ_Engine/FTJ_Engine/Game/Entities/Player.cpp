#include "Player.h"
#include "../../Core/Events/Event.h"
#include "../../Core/Input/InputManager.h"

#include "../../Core/FTJ_Console.h"

#include "../AttackCommand.h"

//char* AttackNames[] = { "PUNCH","KICK","JUMP"};

char* Combos[] = { "JJJ", "KKL", "JKLL", "JKLJKK" };
char* ComboNames[] = { "UPPER_CUT!", "WHEEL_KICK!", "KIKOKEN!!", "HADOKEN!!!" };

CPlayer::CPlayer() : CListener(this)
{
}

CPlayer::~CPlayer()
{

}

/*virtual*/ void CPlayer::HandleEvent(const CEvent* pEvent) /*override*/
{
}

/*virtual*/ void CPlayer::Update(const float _fDeltaTime) /*override*/
{
	//Actualizar cola
	//Si el movimiento mas antiguo ya fue procesado, eliminarlo de la cola
	//*Para simular el procesamiento de un movimiento usando el tiempo
	//almacenado en el comando, a traves de la funcion GetAttackDuration()
}

//Func - Attack: Invocada por el AttackCommand
void CPlayer::Attack(CAttackCommand* _command)
{
	//Agregar nuevo/ultimo comando a la cola

	//Generar secuencia de caracteres basado en la cola

	//Validar si la secuencia es igual a alguno de los combos
	  //SI es un combo:
		//Imprimir nombre del combo
		//vaciar la cola
	  //NO es un combo:
	  //Imprimir nombre del ultimo moviemiento: PUNCH, KICK o JUMP
}