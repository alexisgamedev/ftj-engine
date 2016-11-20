#include "CameraBehavior.h"
#include "../../Core/Input/InputManager.h"

#include "../../Core/Entity/GameObject.h"
#include "../../Core/Entity/Transform.h"

#include "../../Core/FTJ_Console.h"

using namespace FTJ;

CameraBehavior::CameraBehavior(FTJ::CGameObject* _go) : FTJ::IBehavior(_go)
{
	OEAddComponent(_go, this);
}

CameraBehavior::~CameraBehavior()
{
}

/*virtual*/ void CameraBehavior::Update(const float fDeltaTime)
{
	CTransform* transform = GetGameObject()->GetTransform();

	auto mouseInfo = CInputManager::GetInstance()->GetMouseInput();

	//if (true == CInputManager::GetInstance()->GetKeyDown(VK_LBUTTON))
	{
		float deltaX = (int)mouseInfo.x - (int)mouseInfo.prevX;
		float deltaY = (int)mouseInfo.y - (int)mouseInfo.prevY;

		const float sensitivity = 1.f;

		if (abs(deltaX) > abs(deltaY))
		{
			XMVECTOR ejeY = transform->GetUp();

			float angle = deltaX / 800;
			transform->Rotate(ejeY, angle * sensitivity);
		}
		else if (abs(deltaY) > abs(deltaX))
		{
			XMVECTOR ejeX = transform->GetRight();

			float angle = deltaY / 800;
			transform->Rotate(ejeX, angle * sensitivity);
		}
	}
	//else
	//{
	//	float angleY = deltaX / 800;
	//	float angleX = deltaY / 800;

	//	XMMATRIX rotY = XMMatrixRotationNormal(transform->GetUp(), angleY);
	//	XMMATRIX rotX = XMMatrixRotationNormal(transform->GetRight(), angleX);

	//	XMMATRIX rotationM = rotY * rotX;

	//	transform->Multiply(rotationM);
	//}
}
