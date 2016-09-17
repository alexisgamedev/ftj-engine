#pragma once

#include <DirectXMath.h>

using namespace DirectX;

typedef unsigned int uint;

class Texture;

namespace FTJ
{

	enum RotationAxis
	{
		X_AXIS, Y_AXIS, Z_AXIS
	};

	class IEntity
	{
	protected:
		unsigned int m_EntityID;

		XMVECTOR m_v3Scale;
		XMMATRIX m_Transform;//stores position

	public:
		IEntity();
		virtual ~IEntity();

		void SetPosition(float x, float y, float z);
		void SetPosition(XMVECTOR& _newPosition);
		void ScaleUniform(float _scale);
		//void SetRotation(btQuaternion& _newRotation);

		//btQuaternion GetRotation() const { return m_Transform.getRotation(); }

		XMVECTOR GetForward() const;
		XMVECTOR GetRight() const;

		void Translate(XMVECTOR& _translation);

		DirectX::XMMATRIX CalculateWorldMatrix();
		//void RotateAxis(RotationAxis axis, float _fRadians);

		XMVECTOR GetPosition() const;// { return m_Transform.getOrigin(); }
	};

}