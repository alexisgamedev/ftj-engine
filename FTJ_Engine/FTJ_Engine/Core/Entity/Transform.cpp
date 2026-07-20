#include "Transform.h"
#include "GameObject.h"

namespace FTJ
{
	CTransform::CTransform(CGameObject* _owner) : IComponent(_owner)
	{
		OEAddComponent(m_pGameObject, this);

		m_Transform = XMMatrixIdentity();
		
		ScaleUniform(1.f);
	}

	CTransform::~CTransform()
	{
	}

	void CTransform::SetPosition(float x, float y, float z)
	{
		XMFLOAT3 pos = { x, y, z };
		SetPosition(XMLoadFloat3(&pos));
	}
	void CTransform::SetPosition(XMVECTOR& _newPosition)
	{
		this->m_Transform.r[3] = _newPosition;
	}

	XMVECTOR CTransform::GetPosition() const// { return m_Transform.getOrigin(); }
	{
		return this->m_Transform.r[3];
	}

	void CTransform::ScaleUniform(float _scale)
	{
		m_v3Scale.m128_f32[0] = _scale;
		m_v3Scale.m128_f32[1] = _scale; 
		m_v3Scale.m128_f32[2] = _scale;
	}

	XMVECTOR CTransform::GetForward() const
	{
		return this->m_Transform.r[2];
	}
	XMVECTOR CTransform::GetUp() const
	{
		return this->m_Transform.r[1];
	}

	XMVECTOR CTransform::GetRight() const
	{
		return this->m_Transform.r[0];
	}

	void CTransform::RotateAxis(RotationAxis axis, float _fRadians)
	{
		XMVECTOR _axis;
		XMVectorSet(0.f, 0.f, 0.f, 0.f);
		_axis.m128_f32[axis] = 1.f;
		XMMATRIX vRot = XMMatrixRotationAxis(_axis, _fRadians);

		m_Transform *= vRot;
	}

	void CTransform::Rotate(XMVECTOR _vector, float _fRadians)
	{
		XMMATRIX vRot = XMMatrixRotationAxis(_vector, _fRadians);
		m_Transform = XMMatrixMultiply(m_Transform, vRot);
	}

	//FUNC used by render manager for drawing
	DirectX::XMMATRIX CTransform::CalculateWorldMatrix()
	{
		return this->m_Transform;
	}


	void CTransform::Translate(float _x, float _y, float _z)
	{
		XMFLOAT3 translation = { _x, _y, _z };
		Translate(XMLoadFloat3(&translation));
	}
	void CTransform::Translate(XMVECTOR& _translation)
	{
		m_Transform.r[3] += _translation;
	}

	//==
	void CTransform::LookAt(XMVECTOR _targetPosition)
	{
		XMVECTOR worldY = { 0, 1, 0, 0 };
		m_Transform = XMMatrixLookAtLH(GetPosition(), _targetPosition, worldY);
	}
}