#pragma once

#include "Converter_Defines.h"

NS_BEGIN(Engine)

class CConverter_Anim final
{
private:
	CConverter_Anim();
public:
	~CConverter_Anim() = default;

public:
	bool_t Convert_Anim(const char* pFilePath);

};

NS_END