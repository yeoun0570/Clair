#pragma once

#include "Client_Defines.h"
#include "Engine_Defines.h"

#include "Editor_Enum.h"
#include "Editor_Struct.h"

using namespace Editor;

#pragma region IMGUI

/* 엔진의 '#define new DBG_NEW'가 imgui.h의 operator new를 망가뜨리므로,
   ImGui 헤더를 읽는 동안만 new 매크로를 잠시 꺼 두었다가 다시 되돌린다. */
#pragma push_macro("new")
#undef new

#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

#pragma pop_macro("new")

   /* ImGui 메시지 처리 함수 선언 (imgui_impl_win32.h에서 #if 0으로 막혀 있어서 직접 선언) */
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

#pragma endregion
