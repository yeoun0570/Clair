
#include "../../../../EngineSDK/hlsl/Engine_PixelShader_Defines.hlsli"

texture2D g_DiffuseTexture[1] : register(t0);

texture2D g_IrisTexture : register(t1); /* 눈 : 홍채 결 (json textures[5]) */
texture2D g_PaletteTexture : register(t2); /* 눈 : 눈 색 팔레트 (json textures[6]) */


/* CMaterial 이 보내는 MATERIAL_DESC 와 같은 순서, 같은 크기 (192바이트) */
cbuffer MaterialBuffer : register(b2)
{
    uint g_iMtrlType;
    uint g_iMtrlMode;
    float g_fAlphaCutoff;
    float g_fRoughness;

    float g_fMetallic;
    float g_fNormalStrength;
    float2 g_vMtrlPadding;

    float4 g_vMtrlParams[10]; /* json parameters[40] : n 번 값 = g_vMtrlParams[n / 4][n % 4] */
};

struct Pixel_In
{
    float4 vPosition : SV_POSITION;
    float4 vNormal : NORMAL;
    float2 vTexcoord : TEXCOORD0;
    float4 vWorldPos : TEXCOORD1;
};

struct Pixel_Out
{
    float4 vColor : SV_TARGET0; 
};

Pixel_Out main(Pixel_In In)
{
    Pixel_Out Out;
    
    /* 재질 텍스처 입히기 0.3 투명도 이하면 알파테스트 */
    vector  vMtrlDiffuse = g_DiffuseTexture[0].Sample(g_LinearSampler, In.vTexcoord);
    if (vMtrlDiffuse.a < 0.3f)
        discard;
    
        
    /* 눈 : 눈알 UV 의 가운데(0.5, 0.5)가 동공. 반지름 안쪽을 홍채로 칠한다 */
    if (3 == g_iMtrlType)
    {
        /* 흰자 : 너무 하얗지 않게 조금 어둡게 */
        vMtrlDiffuse.rgb *= 0.85f;

        float fIrisRadius = 0.19f * g_vMtrlParams[1].y; /* 홍채 크기 */
        float2 vFromCenter = In.vTexcoord - 0.5f;
        float fDist = length(vFromCenter) / fIrisRadius;

        if (fDist < 1.f)
        {
            /* 동공 키우기 : 가운데일수록 텍스처를 더 확대해서 읽는다 (가장자리 1 은 그대로)
            fPupilScale 이 1 이면 원래 크기, 클수록 동공이 커진다 */
            float fPupilScale = 1.6f;
            float fWarp = pow(fDist, fPupilScale) / max(fDist, 0.0001f);
            float2 vIrisUV = vFromCenter / fIrisRadius * fWarp * 0.5f + 0.5f;
            float fDetail = g_IrisTexture.Sample(g_LinearSampler, vIrisUV).r;
            vector vIrisColor = g_PaletteTexture.Sample(g_LinearSampler, g_vMtrlParams[3].xy);

            float fRing = lerp(1.f, 0.8f, smoothstep(0.75f, 1.f, fDist)); /* 홍채 테두리 */

            float fBlend = smoothstep(1.f, 0.9f, fDist);
            vMtrlDiffuse.rgb = lerp(vMtrlDiffuse.rgb, vIrisColor.rgb * fDetail * 2.f * fRing, fBlend);
        }
    }
    
    /* 머리카락 : parameters[4~6] = 머리색 = g_vMtrlParams[1].xyz (선형 색 → 화면용으로 바꿔서 곱함) */
    if (1 == g_iMtrlType)
        vMtrlDiffuse.rgb *= pow(g_vMtrlParams[1].xyz, 1.f / 2.2f);
    
    float fShade = max(dot(normalize(g_vLightDir) * -1.f, In.vNormal), 0.f);
    
    
    vector vLook = In.vWorldPos - g_vCamPosition;
    vector vReflect = reflect(normalize(g_vLightDir), In.vNormal);
    
    float fSpecular = pow(max(dot(normalize(vLook) * -1.f, normalize(vReflect)), 0.f), 50.f);
    
    /* 눈은 젖어 있어서 반사광이 작고 강하다 */
    float fSpecPower = (3 == g_iMtrlType) ? 0.8f : 0.2f;
    
    Out.vColor = g_vLightDiffuse * vMtrlDiffuse * saturate(fShade + (g_vLightAmbient * g_vMtrlAmbient)) 
        + (g_vLightSpecular * g_vMtrlSpecular) * fSpecular * fSpecPower;
    
    return Out;
}