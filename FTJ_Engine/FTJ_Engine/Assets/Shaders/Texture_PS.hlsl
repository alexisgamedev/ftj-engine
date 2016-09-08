
texture2D baseTexture : register(t0); // first texture

SamplerState filters[2] : register(s0); // filter 0 using CLAMP, filter 1 using WRAP

// Pixel shader performing multi-texturing with a detail texture on a second UV channel
// A simple optimization would be to pack both UV sets into a single register
float4 main(float4 baseUV : UV) : SV_TARGET
{
	float4 baseColor = baseTexture.Sample(filters[0], baseUV);// get base color
	float4 finalColor;

	finalColor[0] = baseColor[1];
	finalColor[1] = baseColor[3];
	finalColor[2] = baseColor[0];
	finalColor[3] = baseColor[2];

	return finalColor;// finalColor; // return a transition based on the detail alpha
}