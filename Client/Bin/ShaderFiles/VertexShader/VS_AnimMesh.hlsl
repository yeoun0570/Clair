
#include "../../../../EngineSDK/hlsl/Engine_VertexShader_Defines.hlsli"

cbuffer BoneMatrices : register(b2)
{
   row_major float4x4 g_BoneMatrices[512];
}


struct Vertex_In
{
    float3 vPosition : POSITION;
    float3 vNormal : NORMAL;
    float3 vTangent : TANGENT;
    float3 vBinormal : BINORMAL;
    float2 vTexcoord : TEXCOORD0;
    uint4  vBlendIndex : BLENDINDEX;
    float4 vBlendWeight: BLENDWEIGHT;
    uint4 vBlendIndex2 : BLENDINDEX1;
    float4 vBlendWeight2 : BLENDWEIGHT1;
};

struct Vertex_Out
{
    float4 vPosition : SV_POSITION;
    float4 vNormal : NORMAL;
    float2 vTexcoord : TEXCOORD0;
    float4 vWorldPos : TEXCOORD1;
};

Vertex_Out main(Vertex_In In)
{
    Vertex_Out Out;
    
    float4x4 BoneMatrix = g_BoneMatrices[In.vBlendIndex.x] * In.vBlendWeight.x +
        g_BoneMatrices[In.vBlendIndex.y] * In.vBlendWeight.y +
        g_BoneMatrices[In.vBlendIndex.z] * In.vBlendWeight.z +
        g_BoneMatrices[In.vBlendIndex.w] * In.vBlendWeight.w +
        g_BoneMatrices[In.vBlendIndex2.x] * In.vBlendWeight2.x +
        g_BoneMatrices[In.vBlendIndex2.y] * In.vBlendWeight2.y +
        g_BoneMatrices[In.vBlendIndex2.z] * In.vBlendWeight2.z +
        g_BoneMatrices[In.vBlendIndex2.w] * In.vBlendWeight2.w;
    
    vector vPosition = mul(vector(In.vPosition, 1.f), BoneMatrix);
    vector vNormal = mul(vector(In.vNormal, 0.f), BoneMatrix);
    
    
    matrix matWV, matWVP;
    
    matWV = mul(g_WorldMatrix, g_ViewMatrix);
    matWVP = mul(matWV, g_ProjMatrix);
    
    
    
    
    
    Out.vPosition = mul(vPosition, matWVP);
    Out.vNormal = normalize(mul(vNormal, g_WorldMatrix));
    Out.vTexcoord = In.vTexcoord;
    Out.vWorldPos = mul(vPosition, g_WorldMatrix); /* 뼈 변형이 적용된 위치 */
    
    return Out;
}
