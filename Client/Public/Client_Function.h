#pragma once

#include "Client_Struct.h"

namespace Client
{
	/* 맵 파일을 읽는다. Editor와 Client가 같이 쓴다. */
	inline HRESULT Read_MapFile(const wchar_t* pFilePath, vector<MAP_OBJECT_DESC>& OutObjects)
	{
		OutObjects.clear();

		/* 1. 파일을 연다 (없으면 실패) */
		HANDLE		hFile = CreateFile(pFilePath, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
		if (INVALID_HANDLE_VALUE == hFile)
			return E_FAIL;

		/* 2. 머리말을 읽고, 우리가 만든 맵 파일이 맞는지 검사한다 */
		MAP_HEADER		Header{};

		if (false == Read(hFile, Header)
			|| 0 != memcmp(Header.szMagic, "CMAP", 4)
			|| 1 != Header.iVersion)
		{
			CloseHandle(hFile);
			return E_FAIL;
		}

		/* 3. 파일 크기가 개수와 맞는지 검사한다 (중간에 잘린 파일 거르기) */
		uint64_t		iExpectedSize = sizeof(MAP_HEADER) + sizeof(MAP_OBJECT_DESC) * static_cast<uint64_t>(Header.iNumObjects);

		if (iExpectedSize != GetFileSize(hFile, nullptr))
		{
			CloseHandle(hFile);
			return E_FAIL;
		}

		/* 4. 오브젝트를 하나씩 읽는다 */
		for (uint32_t i = 0; i < Header.iNumObjects; ++i)
		{
			MAP_OBJECT_DESC		Object{};

			if (false == Read(hFile, Object))
			{
				CloseHandle(hFile);
				return E_FAIL;
			}

			OutObjects.push_back(Object);
		}

		CloseHandle(hFile);

		return S_OK;
	}
}