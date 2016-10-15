struct PS_INPUT
{
	float4 posW : SV_POSITION;
	float4 pos	: POSITION;
	float2 UV	: TEXCOORD;
	float3 Nrms	: NORMALS;

	float4 lightViewPosition : TEXCOORD1;
};

cbuffer OBJECTINFO : register(b0)
{
	float4  objectColor;
	int	blendingMode;
	int lightingMode;
	int shadowMode;//0 ignore, 1 receive
	//
	int colorPadding;
};

cbuffer LIGHTINFO : register(b1)
{
	uint uNumOfDirectionalLights;
	uint uNumOfPointLights;
	uint uNumOfSpotLights;
	uint upadding;
};

struct TDirectionalLightInfo
{
	float4		v4Direction;
	float4		v4Position;
	float4		v4Color;
};

cbuffer DIRECTIONALLIGHTS : register(b2)
{
	TDirectionalLightInfo directionalLights[2];
};

struct TPointLightInfo
{
	float4		v4Pos;
	float4		v4Color;
};

cbuffer POINTLIGHTS : register(b3)
{
	TPointLightInfo pointLights[50];
};

struct TSpotLightInfo
{
	float4		v4Pos;
	float4		v4Color;
	float4		v4ConeDirection;
	float4		v4ConeRatios;
};

cbuffer SPOTLIGHTS : register(b4)
{
	TSpotLightInfo spotLights[10];
};

cbuffer SCENE : register(b5)
{
	float4x4 viewMatrix;
	float4x4 projectionMatrix;
	float4x4 lightViewProj;
	float4   cameraPos;
	float4   cameraUp;
}


texture2D baseTexture : register(t0); // first texture
Texture2D shadowMapTexture : register(t1);

SamplerState SampleTypeClamp : register(s0);
SamplerState SampleTypeWrap  : register(s1);

float4 main(PS_INPUT input) : SV_TARGET
{
	float4 AmbientLight = float4(0.3, 0.3, 0.3, 1);
	float4 SurfaceColor = baseTexture.Sample(SampleTypeWrap, input.UV.xy);
	float4	SurfacePos = input.pos;
	float4	SurfaceNormal = normalize(float4(input.Nrms, 0));

	//COLOR BLENDING
#if 1
	if (blendingMode & 1)
		SurfaceColor = 1 - ((1 - SurfaceColor) * (1 - objectColor));
	else if (blendingMode & 0x2)
	{
		float4 cNew;
		cNew = step(0.5, SurfaceColor);
		cNew = lerp(
			SurfaceColor*objectColor * 2.0,
			1.0 - (2.0*(1.0 - SurfaceColor)*(1.0 - objectColor)),
			cNew);
		cNew.a = 1.0;

		SurfaceColor = cNew;
	}
	else
		//MULTIPLY
		SurfaceColor *= objectColor;
#endif

#if 1
	//re-homogenize position after interpolation
	float3 lpos = input.lightViewPosition.xyz / input.lightViewPosition.w;
		//transform clip space coords to texture space coords (-1:1 to 0:1)
		lpos.x = lpos.x / 2 + 0.5;
	lpos.y = lpos.y / -2 + 0.5;
	float shadowMapDepth = shadowMapTexture.Sample(SampleTypeClamp, lpos.xy).r;
#endif

	// Directional Lights
	float4	 DirectionalLights = float4(0, 0, 0, 0);
	float depthValue = lpos.z - 0.0025f;//apply bias

	if (shadowMode == 0)
		shadowMapDepth = 2.0f;
	if (shadowMapDepth > depthValue)//is lit by directional light
	{
		for (uint iDirectionalLight = 0; iDirectionalLight < uNumOfDirectionalLights; iDirectionalLight++)
		{
			//float4 lightDirection = normalize(directionalLights[iDirectionalLight].v4Position - input.pos); //based on light pos
			float4 lightDirection = float4(normalize(directionalLights[iDirectionalLight].v4Direction.xyz), 1);

			float	DirectionalLightRatio = saturate(dot(-lightDirection, SurfaceNormal));
			float4	DirectionalLight = directionalLights[iDirectionalLight].v4Color;
			DirectionalLight *= DirectionalLightRatio;

			if (lightingMode & 1)
			{
				float specularIntensity = 9.0f;
				float specularPower = 1.5f;
				float4 specularColor = float4(1, 1, 1, 1);

					float3 reflectionVector = normalize(reflect(lightDirection, SurfaceNormal)).xyz;
					float3 directionToCamera = normalize(cameraPos.xyz - input.pos.xyz);
					float specMod = specularIntensity * pow(
					saturate(dot(reflectionVector, directionToCamera)),
					specularPower);
				float4 finalSpecular = specMod /** specular //from specular map */ * specularColor;

				DirectionalLight *= finalSpecular;
			}
			DirectionalLights += DirectionalLight;
		}
	}

	// Point Lights
	float4	 PointLights = float4(0, 0, 0, 0);
		for (uint iPointLight = 0; iPointLight < uNumOfPointLights; iPointLight++)
		{
			float4	PointLightDirection = normalize(pointLights[iPointLight].v4Pos - SurfacePos);

				float	PointDistanceFromLight = length(pointLights[iPointLight].v4Pos.xyz - SurfacePos.xyz),
				PointAttenuation = 1.0 - saturate(PointDistanceFromLight / pointLights[iPointLight].v4Color.w),
				PointLightRatio = saturate(dot(PointLightDirection, SurfaceNormal));

			float4 PointLight;
			PointLight = PointAttenuation * PointLightRatio * float4(pointLights[iPointLight].v4Color.xyz, 1);
			PointLights += PointLight;
		}

	// Spot Lights
	float4	 SpotLights = float4(0, 0, 0, 0);
		for (uint iSpotLight = 0; iSpotLight < uNumOfSpotLights; iSpotLight++)
		{
			float4	SpotLightDirection = normalize(spotLights[iSpotLight].v4Pos - SurfacePos);

				float	SpotDistanceFromLight = length(spotLights[iSpotLight].v4Pos - SurfacePos),
				SpotAttenuation = 1.0 - saturate(SpotDistanceFromLight / spotLights[iSpotLight].v4ConeRatios.z),
				SpotSurfaceRatio = saturate(dot(-SpotLightDirection, spotLights[iSpotLight].v4ConeDirection)),
				SpotConeAttenuation = 1.0 - saturate((spotLights[iSpotLight].v4ConeRatios.x - SpotSurfaceRatio) / (spotLights[iSpotLight].v4ConeRatios.x - spotLights[iSpotLight].v4ConeRatios.y)),
				SpotLightRatio = saturate(dot(SpotLightDirection, SurfaceNormal));

			float4 SpotLight = SpotAttenuation * SpotConeAttenuation * SpotLightRatio * spotLights[iSpotLight].v4Color;
				SpotLights += SpotLight;
		}
	SurfaceColor *= saturate(AmbientLight + DirectionalLights + PointLights + SpotLights);

	return SurfaceColor;
}