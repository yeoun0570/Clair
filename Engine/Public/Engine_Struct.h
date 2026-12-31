#ifndef Engine_Struct_h__
#define Engine_Struct_h__

namespace Engine
{
	typedef struct tagEngineDesc
	{
		HINSTANCE		hInstance;
		HWND			hWnd;
		WINMODE			eWinMode;
		uint32_t		iWinSizeX;
		uint32_t		iWinSizeY;
		uint32_t		iNumLevels;
	}ENGINE_DESC;

	typedef struct tagKeyFrame
	{
		XMFLOAT3		vScale;
		XMFLOAT4		vRotation;
		XMFLOAT3		vPosition;
		float			fTrackPosition;
	}KEYFRAME;

	typedef struct tagLightDesc
	{
		XMFLOAT4		vDirection;
		XMFLOAT4		vPosition;
		XMFLOAT4		vRange;

		XMFLOAT4		vDiffuse;
		XMFLOAT4		vAmbient;
		XMFLOAT4		vSpecular;
	}LIGHT_DESC;

	typedef struct tagPipelineDesc
	{
		XMFLOAT4X4		OrthoTransformMatrix[ETOUI(D3DTS::END)];
		XMFLOAT4X4		OrthoTransformMatrix_Inverse[ETOUI(D3DTS::END)];
		XMFLOAT4X4		TransformMatrix[ETOUI(D3DTS::END)];
		XMFLOAT4X4		TransformMatrix_Inverse[ETOUI(D3DTS::END)];
		XMFLOAT4		vCamPosition;		
	}PIPELINE_DESC;

	typedef struct tagVertexPositionTexcoord
	{
		XMFLOAT3			vPosition;
		XMFLOAT2			vTexcoord;

		static const unsigned int			   iNumElements = { 2 };

		static constexpr D3D11_INPUT_ELEMENT_DESC        Elements[2] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};
	}VTXPOSTEX;

	typedef struct tagVertexPositionNormalTexcoord
	{
		XMFLOAT3			vPosition;
		XMFLOAT3			vNormal;
		XMFLOAT2			vTexcoord;

		static const unsigned int			   iNumElements = { 3 };

		static constexpr D3D11_INPUT_ELEMENT_DESC        Elements[iNumElements] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};
	}VTXNORTEX;

	typedef struct tagVertexCube
	{
		XMFLOAT3			vPosition;
		XMFLOAT3			vTexcoord;

		static const unsigned int			   iNumElements = { 2 };

		static constexpr D3D11_INPUT_ELEMENT_DESC        Elements[2] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};
	}VTXCUBE;

	typedef struct tagVertexMesh
	{
		XMFLOAT3			vPosition;
		XMFLOAT3			vNormal;
		XMFLOAT3			vTangent;
		XMFLOAT3			vBinormal;
		XMFLOAT2			vTexcoord;

		static const unsigned int			   iNumElements = { 5 };

		static constexpr D3D11_INPUT_ELEMENT_DESC        Elements[iNumElements] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "BINORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 36, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 48, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};
	}VTXMESH;

	typedef struct tagVertexAnimationMesh
	{
		XMFLOAT3			vPosition;
		XMFLOAT3			vNormal;
		XMFLOAT3			vTangent;
		XMFLOAT3			vBinormal;
		XMFLOAT2			vTexcoord;
		XMUINT4				vBlendIndex;
		XMFLOAT4			vBlendWeight;		
		XMUINT4				vBlendIndex2;
		XMFLOAT4			vBlendWeight2;

		static const unsigned int			   iNumElements = { 9 };

		static constexpr D3D11_INPUT_ELEMENT_DESC        Elements[iNumElements] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "BINORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 36, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 48, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "BLENDINDEX", 0, DXGI_FORMAT_R32G32B32A32_UINT, 0, 56, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "BLENDWEIGHT", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 72, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "BLENDINDEX", 1, DXGI_FORMAT_R32G32B32A32_UINT, 0, 88, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "BLENDWEIGHT", 1, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 104, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};
	}VTXANIMMESH;




	typedef struct tagMaterialDesc
	{
		/* .model 에 저장된 json 재질 정보. 상수 버퍼로 그대로 PS 에 보낸다 (192바이트) 
			일단 다 가져온 후에 전부 사용하는 방식보다는 필요한 것만 꺼내쓰기 */

		uint32_t		iType;				/* parameters[0] : 1 머리카락, 2 피부, 3 눈 ... (json 없으면 0) */
		uint32_t		iMode;				/* 0 불투명, 1 잘라내기, 2 반투명 (추정) */
		f32_t			fAlphaCutoff;
		f32_t			fRoughness;

		f32_t			fMetallic;
		f32_t			fNormalStrength;
		f32_t			fPadding[2];		/* 16바이트 단위 맞춤 */

		f32_t			Params[40];			/* json parameters 그대로. PS 에서는 float4 10개로 받는다 */
	}MATERIAL_DESC;
}


#endif // Engine_Struct_h__
