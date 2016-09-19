#pragma once

#include <DirectXMath.h>

using namespace DirectX;

namespace FTJ
{
	namespace ShaderDefinitions
	{

		struct SCENE_BUFFER
		{
			XMMATRIX viewMatrix;
			XMMATRIX projMatrix;
			XMMATRIX worldMatrix;
		};

	}
}