#include "Camera.h"

namespace FTJ
{

	CCamera::CCamera(CGameObject* _owner) : IComponent(_owner)
	{
	}


	CCamera::~CCamera()
	{
	}
	void CCamera::CalculateMVP(XMMATRIX& _rotation, XMMATRIX& _translation)
	{
		m_MVP.viewMatrix = XMMatrixMultiply(_rotation, _translation);
		XMVECTOR determinant = XMMatrixDeterminant(m_MVP.viewMatrix);
		m_MVP.viewMatrix = XMMatrixInverse(&determinant, m_MVP.viewMatrix);
	}
	void CCamera::CalculateMVP()
	{
		//XMMATRIX _translation = XMMatrixTranslation(
		//	GetPosition().m128_f32[0],
		//	GetPosition().y(),
		//	GetPosition().z());

		//XMVECTOR quat = m_Transform.getRotation().get128();
		//XMMATRIX _rotation = XMMatrixRotationQuaternion(quat);

		//m_MVP.viewMatrix = XMMatrixMultiply(_rotation, _translation);
		XMVECTOR determinant = XMMatrixDeterminant(m_MVP.viewMatrix);
		m_MVP.viewMatrix = XMMatrixInverse(&determinant, m_MVP.viewMatrix);
	}

}