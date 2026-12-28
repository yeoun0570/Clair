#pragma once

namespace Editor
{
	typedef struct tagPlaceableDesc
	{
		PLACETYPE eType = { PLACETYPE::END };
		const char* pName = { nullptr };	/* ImGui에 보이는 이름 */
		wstring_t strPrototypeTag;			/* 복제할 원형 */
		wstring_t strLayerTag;

	}PLACEABLE_DESC;
}