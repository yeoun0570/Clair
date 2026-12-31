#pragma once

#include "Engine_Defines.h"

/* 맵 파일(.map)의 구조 : Editor가 저장하고 Client가 읽는다. */
namespace Client
{
	/* 파일 맨 앞에 한 번 */
	typedef struct tagMapHeader
	{
		char_t		szMagic[4] = {};		/* 맵 파일이 맞는지 확인하는 표시 "CMAP" */
		uint32_t	iVersion = { 0 };		/* 아래 구조체를 바꾸면 1씩 올린다 */
		uint32_t	iNumObjects = { 0 };
	}MAP_HEADER;

	/* 오브젝트마다 하나씩 */
	typedef struct tagMapObjectDesc
	{
		wchar_t		szPrototypeTag[MAX_PATH] = {};
		wchar_t		szLayerTag[MAX_PATH] = {};
		char_t		szName[MAX_PATH] = {};
		float3_t	vPosition = {};
		float3_t	vRotation = {};			/* 단위 : 도 */
		float3_t	vScale = {};
	}MAP_OBJECT_DESC;
}