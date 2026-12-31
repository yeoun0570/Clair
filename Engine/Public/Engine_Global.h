#pragma once

namespace Engine
{
	static const wstring	g_strTransformComTag = { TEXT("Com_Transform") };

	static const wstring			g_strLinearSamplerTag = { TEXT("Sampler_Linear") };
	static const D3D11_SAMPLER_DESC g_LinearSampler = {
		.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR, 	
		.AddressU = D3D11_TEXTURE_ADDRESS_WRAP, 
		.AddressV = D3D11_TEXTURE_ADDRESS_WRAP,
		.AddressW = D3D11_TEXTURE_ADDRESS_WRAP,
		.MinLOD = 0.f, 
		.MaxLOD = D3D11_FLOAT32_MAX
	};

	static const wstring			g_strPointSamplerTag = { TEXT("Sampler_Point") };
	static const D3D11_SAMPLER_DESC g_PointSampler = {
		.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT,
		.AddressU = D3D11_TEXTURE_ADDRESS_WRAP,
		.AddressV = D3D11_TEXTURE_ADDRESS_WRAP,
		.AddressW = D3D11_TEXTURE_ADDRESS_WRAP,
		.MinLOD = 0.f,
		.MaxLOD = D3D11_FLOAT32_MAX
	};


	static const wstring			g_strRSTag_Default = { TEXT("RS_Default") };
	static const D3D11_RASTERIZER_DESC g_RSDefault = {
		.FillMode = D3D11_FILL_SOLID,
		.CullMode = D3D11_CULL_BACK,
		.FrontCounterClockwise = false,
	};

	static const wstring			g_strRSTag_Wireframe = { TEXT("RS_Wireframe") };
	static const D3D11_RASTERIZER_DESC g_RSWireframe = {
		.FillMode = D3D11_FILL_WIREFRAME,
		.CullMode = D3D11_CULL_BACK,
		.FrontCounterClockwise = false,
	};

	static const wstring			g_strRSTag_NoCull = { TEXT("RS_NoCull") };
	static const D3D11_RASTERIZER_DESC g_RSNoCull = {
		.FillMode = D3D11_FILL_SOLID,
		.CullMode = D3D11_CULL_NONE,
		.FrontCounterClockwise = false,
	};


	static const wstring			g_strDSSTag_Default = { TEXT("DSS_Default") };
	static const D3D11_DEPTH_STENCIL_DESC g_DSSDefault = {
		.DepthEnable = true,
		.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL,
		.DepthFunc = D3D11_COMPARISON_LESS_EQUAL,
	};

	static const wstring			g_strDSSTag_NonZ = { TEXT("DSS_NonZ") };
	static const D3D11_DEPTH_STENCIL_DESC g_DSSNonZ = {
		.DepthEnable = false,
		.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO,
	};


	static const wstring			g_strBSTag_Default = { TEXT("BS_Default") };
	static const D3D11_BLEND_DESC g_BSDefault = {
		.AlphaToCoverageEnable = false,
		.IndependentBlendEnable = false,
		.RenderTarget
		{
			{
				.BlendEnable = false,
				.SrcBlend = D3D11_BLEND_ONE,
				.DestBlend = D3D11_BLEND_ZERO,
				.BlendOp = D3D11_BLEND_OP_ADD,
				.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL
			},
		}
	};

	static const wstring			g_strBSTag_AlphaBlend = { TEXT("BS_AlphaBlend") };
	static const D3D11_BLEND_DESC g_BSAlphaBlend = {
		.AlphaToCoverageEnable = false,
		.IndependentBlendEnable = true,
		.RenderTarget
		{
			// 0 ~ 7까지 모두 동일
			{.BlendEnable = true, .SrcBlend = D3D11_BLEND_SRC_ALPHA, .DestBlend = D3D11_BLEND_INV_SRC_ALPHA, .BlendOp = D3D11_BLEND_OP_ADD, .SrcBlendAlpha = D3D11_BLEND_ONE, .DestBlendAlpha = D3D11_BLEND_ZERO, .BlendOpAlpha = D3D11_BLEND_OP_ADD, .RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL },
			{.BlendEnable = true, .SrcBlend = D3D11_BLEND_SRC_ALPHA, .DestBlend = D3D11_BLEND_INV_SRC_ALPHA, .BlendOp = D3D11_BLEND_OP_ADD, .SrcBlendAlpha = D3D11_BLEND_ONE, .DestBlendAlpha = D3D11_BLEND_ZERO, .BlendOpAlpha = D3D11_BLEND_OP_ADD, .RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL },
			{.BlendEnable = true, .SrcBlend = D3D11_BLEND_SRC_ALPHA, .DestBlend = D3D11_BLEND_INV_SRC_ALPHA, .BlendOp = D3D11_BLEND_OP_ADD, .SrcBlendAlpha = D3D11_BLEND_ONE, .DestBlendAlpha = D3D11_BLEND_ZERO, .BlendOpAlpha = D3D11_BLEND_OP_ADD, .RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL },
			{.BlendEnable = true, .SrcBlend = D3D11_BLEND_SRC_ALPHA, .DestBlend = D3D11_BLEND_INV_SRC_ALPHA, .BlendOp = D3D11_BLEND_OP_ADD, .SrcBlendAlpha = D3D11_BLEND_ONE, .DestBlendAlpha = D3D11_BLEND_ZERO, .BlendOpAlpha = D3D11_BLEND_OP_ADD, .RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL },
			{.BlendEnable = true, .SrcBlend = D3D11_BLEND_SRC_ALPHA, .DestBlend = D3D11_BLEND_INV_SRC_ALPHA, .BlendOp = D3D11_BLEND_OP_ADD, .SrcBlendAlpha = D3D11_BLEND_ONE, .DestBlendAlpha = D3D11_BLEND_ZERO, .BlendOpAlpha = D3D11_BLEND_OP_ADD, .RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL },
			{.BlendEnable = true, .SrcBlend = D3D11_BLEND_SRC_ALPHA, .DestBlend = D3D11_BLEND_INV_SRC_ALPHA, .BlendOp = D3D11_BLEND_OP_ADD, .SrcBlendAlpha = D3D11_BLEND_ONE, .DestBlendAlpha = D3D11_BLEND_ZERO, .BlendOpAlpha = D3D11_BLEND_OP_ADD, .RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL },
			{.BlendEnable = true, .SrcBlend = D3D11_BLEND_SRC_ALPHA, .DestBlend = D3D11_BLEND_INV_SRC_ALPHA, .BlendOp = D3D11_BLEND_OP_ADD, .SrcBlendAlpha = D3D11_BLEND_ONE, .DestBlendAlpha = D3D11_BLEND_ZERO, .BlendOpAlpha = D3D11_BLEND_OP_ADD, .RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL },
			{.BlendEnable = true, .SrcBlend = D3D11_BLEND_SRC_ALPHA, .DestBlend = D3D11_BLEND_INV_SRC_ALPHA, .BlendOp = D3D11_BLEND_OP_ADD, .SrcBlendAlpha = D3D11_BLEND_ONE, .DestBlendAlpha = D3D11_BLEND_ZERO, .BlendOpAlpha = D3D11_BLEND_OP_ADD, .RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL},
		}
	};

}

