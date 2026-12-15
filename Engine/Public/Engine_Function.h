#ifndef Engine_Function_h__
#define Engine_Function_h__

namespace Engine
{
#pragma region READ_HELPER
	/* ReadFile(hFile, &Value, sizeof(Value), &dwByte, nullptr); 를 짧게 쓰기 위한 함수 */
    template<typename T>
    bool_t Read(HANDLE hFile, T& Out)
    {
        DWORD dwByte = 0;
        return ReadFile(hFile, &Out, sizeof(T), &dwByte, nullptr) && dwByte == sizeof(T);
    }

	/* 배열처럼 크기를 직접 정해서 쓸 때 */
	inline bool_t Read_Bytes(HANDLE hFile, void* pData, uint32_t iSize)
	{
		DWORD dwByte = {};
		return ReadFile(hFile, pData, iSize, &dwByte, nullptr) && iSize == dwByte;
	}

	/* 문자열은 항상 MAX_PATH 크기로 고정해서 쓴다. (읽을 때 크기를 알 수 있도록) */
	inline bool_t Read_Name(HANDLE hFile, char_t* pOutName)
	{
		return Read_Bytes(hFile, pOutName, MAX_PATH);
	}
#pragma endregion

}

#endif // Engine_Function_h__
