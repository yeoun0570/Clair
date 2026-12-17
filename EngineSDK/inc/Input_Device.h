#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CInput_Device final
{
private:
	CInput_Device(void);
public:
	~CInput_Device(void) = default;

public:
	int8_t	Get_DIKeyState(uint8_t byKeyID)
	{
		return m_byKeyState[byKeyID];
	}

	int8_t	Get_DIMouseState(DIMK eMouse)
	{
		return m_tMouseState.rgbButtons[ETOUI(eMouse)];
	}

	// 현재 마우스의 특정 축 좌표를 반환
	int32_t Get_DIMouseMove(DIMM eMouseState)
	{
		return *(((int32_t*)&m_tMouseState) + ETOUI(eMouseState));
	}

	/* 키보드 : 막 눌림 / 누르는 중 / 막 뗌 */
	bool_t	Key_Down(uint8_t byKeyID) const
	{
		return Is_Pressed(m_byKeyState[byKeyID]) 
			&& !Is_Pressed(m_byPrevKeyState[byKeyID]);
	}
	bool_t	Key_Pressing(uint8_t byKeyID) const
	{
		return Is_Pressed(m_byKeyState[byKeyID]);
	}
	bool_t	Key_Up(uint8_t byKeyID) const
	{
		return Is_Pressed(m_byKeyState[byKeyID]) 
			&& Is_Pressed(m_byPrevKeyState[byKeyID]);
	}

	/* 마우스 버튼 : 막 눌림 / 누르는 중 / 막 뗌 */
	bool_t	Mouse_Down(DIMK eMouse) const
	{
		return Is_Pressed(m_tMouseState.rgbButtons[ETOUI(eMouse)]) && 
			!Is_Pressed(m_tPrevMouseState.rgbButtons[ETOUI(eMouse)]);
	}
	bool_t	Mouse_Pressing(DIMK eMouse) const
	{
		return Is_Pressed(m_tMouseState.rgbButtons[ETOUI(eMouse)]);
	}
	bool_t	Mouse_Up(DIMK eMouse) const
	{
		return Is_Pressed(m_tMouseState.rgbButtons[ETOUI(eMouse)]) && 
			Is_Pressed(m_tPrevMouseState.rgbButtons[ETOUI(eMouse)]);
	}

public:
	HRESULT Initialize(HINSTANCE hInst, HWND hWnd);
	void	Update(void);

private:
	/* DirectInput은 눌린 키에 0x80 비트를 켜서 알려 준다. */
	static bool_t	Is_Pressed(uint8_t byState)
	{
		return (byState & 0x80) != 0;
	}

private:
	ComPtr<IDirectInput8>		m_pInputSDK = nullptr;

private:	
	ComPtr<IDirectInputDevice8>	m_pKeyBoard = nullptr;
	ComPtr<IDirectInputDevice8>	m_pMouse = nullptr;

private:
	int8_t					m_byKeyState[256] = {};		// 키보드에 있는 모든 키값을 저장하기 위한 변수
	DIMOUSESTATE			m_tMouseState = {};

	int8_t					m_byPrevKeyState[256] = {};	// 지난 프레임의 키보드 상태 (Down/Up 판단용)
	DIMOUSESTATE			m_tPrevMouseState = {};		// 지난 프레임의 마우스 상태 (Down/Up 판단용)

public:
	static unique_ptr<CInput_Device> Create(HINSTANCE hInstance, HWND hWnd);
};

NS_END


