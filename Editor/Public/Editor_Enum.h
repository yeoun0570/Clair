#pragma once

namespace Editor
{
	/* 에디터 작업 모드 : 같은 클릭이라도 모드에 따라 하는 일이 달라진다. */
	enum class EDITMODE { PLACE, SELECT, END };

	/* 배치할 오브젝트의 종류 : ImGui 목록을 나누는 기준 */
	enum class PLACETYPE { CHARACTER, MONSTER, NPC, ENVIROMENT, END };
}