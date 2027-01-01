#pragma once

#include "Editor_Defines.h"
#include "Level.h"

NS_BEGIN(Engine)
class CTransform;
class CVIBuffer_Terrain;
NS_END

NS_BEGIN(Editor)

class CLevel_Editor final : public CLevel
{
private:
	CLevel_Editor(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	virtual ~CLevel_Editor() = default;

public:
	virtual HRESULT Initialize() override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;


private:
	void	Build_ImGui();
	void	Build_MapMenu();
	void	Build_PlacedList();
	void	Render_ImGui();

	HRESULT Ready_Lights();
	HRESULT Ready_Placeables();
	HRESULT Ready_Layer_Camera(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_BackGround(const wstring_t& strLayerTag);


public:
	HRESULT Spawn_On_Terrain(const PLACEABLE_DESC& Desc);
	HRESULT Spawn_Object(const PLACEABLE_DESC& Desc, const float3_t& vPosition, const float3_t& vRotation, const float3_t& vScale);

	void	Select_Object();
	void	Draw_SelectedBox();

	void	Drag_Selected();			/* 왼쪽 드래그로 이동 */
	void	Rotate_Selected_ByWheel();	/* 휠로 Y축 회전 */

	void	Delete_Selected();
	HRESULT Duplicate_Selected();
	void	Clear_Placed();

	HRESULT Save_Map(const wchar_t* pFilePath);
	HRESULT Load_Map(const wchar_t* pFilePath);
	int32_t	Find_Placeable(const wchar_t* pPrototypeTag);	/* 못 찾으면 -1 */

	wstring_t	Get_MapPath();			/* 입력한 이름 -> 파일 경로 */
	void		Refresh_MapList();		/* 폴더에서 맵 이름들을 다시 찾는다 */
	void		Save_NamedMap();
	void		Load_NamedMap();

private:
	shared_ptr<CVIBuffer_Terrain>	m_pTerrainBufferCom = { nullptr };
	shared_ptr<CTransform>			m_pTerrainTransformCom = { nullptr };
	EDITMODE						m_eEditMode = { EDITMODE::PLACE };

	vector<PLACEABLE_DESC>			m_Placeables;
	uint32_t						m_iSelectedPlaceable = { 0 };

	vector<PLACED_DESC>				m_PlacedObjects;				/* 배치된 오브젝트들 */
	int32_t							m_iSelectedPlaced = { -1 };		/* 선택된 번호 (-1 = 없음) */

	float3_t						m_vPlaceRotation = { 0.f, 0.f, 0.f };	/* 배치할 때의 회전 (단위 : 도) */
	float3_t						m_vPlaceScale = { 1.f, 1.f, 1.f };		/* 배치할 때의 크기 (1 = 원래 크기) */

	bool_t							m_isSnapToTerrain = { true };	/* 옮길 때 지형 높이에 붙일지 */

	uint32_t						m_iNextID = { 0 };				/* 다음에 배치할 오브젝트의 고유 번호 */

	char_t							m_szMapName[64] = "Test";		/* 입력 칸에 적힌 맵 이름 (확장자 제외) */
	char_t							m_szCurrentMap[64] = "";		/* 지금 열어 둔 맵 이름 (비어 있으면 새 맵) */
	vector<string>					m_MapNames;						/* 폴더에 있는 맵 이름들 */
	
	bool_t							m_isDragging = { false };		/* 오브젝트를 잡고 있는지 */
	f32_t							m_fDragHeight = {};				/* 드래그할 때 쓰는 수평면의 높이 */
	float3_t						m_vDragOffset = {};				/* 잡은 지점 -> 오브젝트 위치까지의 차이 */

public:
	static shared_ptr<CLevel_Editor> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
};

NS_END