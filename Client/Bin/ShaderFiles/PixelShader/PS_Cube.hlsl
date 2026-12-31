
#include "../../../../EngineSDK/hlsl/Engine_PixelShader_Defines.hlsli"

textureCUBE g_Texture[4] : register(t0);

struct Pixel_In
{
    float4 vPosition : SV_POSITION;
    float3 vTexcoord : TEXCOORD0;
};

struct Pixel_Out
{
    float4 vColor : SV_TARGET0;
};

Pixel_Out main(Pixel_In In)
{
    Pixel_Out Out;
    
    Out.vColor = g_Texture[2].Sample(g_LinearSampler, In.vTexcoord);
    
    return Out;
}
