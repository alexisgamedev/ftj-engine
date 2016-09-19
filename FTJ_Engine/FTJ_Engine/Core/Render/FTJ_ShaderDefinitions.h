#pragma once

#include <DirectXMath.h>

using namespace DirectX;

namespace FTJ
{
	namespace ShaderDefinitions
	{
		enum eDepth
		{
			Playable, HUD
		};

		struct SCENE_BUFFER
		{
			XMMATRIX viewMatrix;
			XMMATRIX projMatrix;
			XMMATRIX worldMatrix;
		};


	}
}