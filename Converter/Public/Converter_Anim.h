#pragma once

#include "Converter_Public.h"

class CConverter_Anim final : public CConverter_Public
{
public:
	CConverter_Anim();
	~CConverter_Anim() = default;

public:
	bool_t Convert_Anim(const char* pFilePath, const char* pSavePath);

private:
#pragma region CHANNEL
	void Write_Channel(HANDLE hFile, const aiNodeAnim* pAIChannel);
#pragma endregion
};