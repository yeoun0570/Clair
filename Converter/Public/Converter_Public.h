#pragma once

#include "Converter_Defines.h"

class CConverter_Public
{
protected:
	CConverter_Public();
public:
	~CConverter_Public() = default;

protected:
#pragma region WRITE_HELPER
	/* WriteFile(hFile, &Value, sizeof(Value), &dwByte, nullptr); 를 짧게 쓰기 위한 함수 */
	template<typename T>
	void Write(HANDLE hFile, const T& Value)
	{
		DWORD   dwByte = {};
		WriteFile(hFile, &Value, sizeof(T), &dwByte, nullptr);
	}

	/* 배열처럼 크기를 직접 정해서 쓸 때 */
	void Write_Bytes(HANDLE hFile, const void* pData, uint32_t iSize)
	{
		DWORD   dwByte = {};
		WriteFile(hFile, pData, iSize, &dwByte, nullptr);
	}

	/* 문자열은 항상 MAX_PATH 크기로 고정해서 쓴다. (읽을 때 크기를 알 수 있도록) */
	void Write_Name(HANDLE hFile, const char* pName)
	{
		char    szName[MAX_PATH] = {};
		strcpy_s(szName, pName);
		Write_Bytes(hFile, szName, MAX_PATH);
	}
#pragma endregion

};

