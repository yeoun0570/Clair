#pragma once

namespace Engine
{
	class CGameObject;
	class CTransform;
}


namespace Editor
{
	/* 맵에 배치 가능한 오브젝트 하나 */
	typedef struct tagPlaceableDesc
	{
		PLACETYPE eType = { PLACETYPE::END };
		const char* pName = { nullptr };	/* ImGui에 보이는 이름 */
		wstring_t strPrototypeTag;			/* 복제할 원형 */
		wstring_t strLayerTag;
		BoundingBox Box;					/* 선택용 상자 (중심, 절반 크기) */

	}PLACEABLE_DESC;



	/* 맵에 실제로 배치된 오브젝트 하나 */
	typedef struct tagPlacedDesc
	{
		PLACEABLE_DESC Desc;
		shared_ptr<CGameObject> pGameObject = { nullptr };
		shared_ptr<CTransform> pTransformCom = { nullptr };
		float3_t vRotation = { 0.f, 0.f, 0.f };
		uint32_t iID = { 0 };				/* 지워도 바뀌지 않는 고유 번호 */
		char_t szName[MAX_PATH] = {};		/* 목록에 보이는 이름 (수정 가능) */

	}PLACED_DESC;
}