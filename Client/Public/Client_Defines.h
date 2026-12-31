#pragma once

#include <windows.h>
#include <process.h>

using namespace std;

namespace Client
{
	static constexpr unsigned int		g_iWinSizeX = { 1280 };
	static constexpr unsigned int		g_iWinSizeY = { 720 };
	
	enum class LEVEL { STATIC, LOADING, LOGO, GAMEPLAY, END };
	enum class SHADER { VERTEX, PIXEL, END };
}

#include "Client_Struct.h"
#include "Client_Function.h"

using namespace Client;

extern HWND g_hWnd;
extern HINSTANCE g_hInstance;
