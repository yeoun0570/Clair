
#include "../Engine_PixelShader_Defines.hlsli"



struct Pixel_In
{
    float4 vPosition : SV_POSITION;

};

struct Pixel_Out
{
    float4 vColor : SV_TARGET0;
};

Pixel_Out main(Pixel_In In)
{
    Pixel_Out Out;
    
    Out.vColor = 1;
    
    return Out;
}