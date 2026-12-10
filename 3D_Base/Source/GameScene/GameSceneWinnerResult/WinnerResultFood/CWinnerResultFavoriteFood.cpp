#include "CWinnerResultFavoriteFood.h"
#include "ResultDataManager/CResultDataManager.h"
#include "GameScene/GameSceneGameMain/IngredientsManager/CIngredientsmanager.h"
#include <cfloat>

namespace
{
	using OL = CSpriteManager::enMeshObjList;

	//食材ごとのモデル.
	struct SFoodMesh
	{
		Ingredients	No;		//食材.
		OL			Mesh;	//使うモデル.
	};
	const SFoodMesh FOOD_MESH_TABLE[] =
	{
		{ Ingredients::NIKU,		OL::S_NIKU		},	//肉.
		{ Ingredients::NINZIN,		OL::S_NINZIN	},	//にんじん.
		{ Ingredients::DAIKON,		OL::S_DAIKON	},	//大根.
		{ Ingredients::ENOKI,		OL::S_ENOKI		},	//エノキ.
		{ Ingredients::HAKUSAI1,	OL::S_HAKUSAI1	},	//白菜.
		{ Ingredients::HAKUSEI2,	OL::S_HAKUSAI2	},	//白菜.
		{ Ingredients::KANI,		OL::S_KANI		},	//カニ.
		{ Ingredients::KUMANOTE,	OL::S_KUMANOTE	},	//クマの手.
		{ Ingredients::NEGI,		OL::S_NEGI		},	//ねぎ.
		{ Ingredients::ROBUSTER,	OL::S_ROBUSTER	},	//ロブスター.
		{ Ingredients::SAKANA,		OL::S_SAKANA	},	//リュウグウノツカイ.
		{ Ingredients::SITAKE,		OL::S_SITAKE	},	//シイタケ.
		{ Ingredients::TAI,			OL::S_TAI		},	//タイ.
		{ Ingredients::TARA,		OL::S_TARA		},	//タラ.
		{ Ingredients::TOUHU,		OL::S_TOUHU		},	//豆腐.
		{ Ingredients::UINNER,		OL::S_UINNER	},	//ウインナー.
	};

	//個人リザルトでの表示位置.
	const D3DXVECTOR2 FOOD_SCREEN_POS[CWinnerResultFavoriteFood::PLAYER_MAX] =
	{
		{  270.f, 515.f },	//プレイヤー壱.
		{  575.f, 515.f },	//プレイヤー弐.
		{  880.f, 515.f },	//プレイヤー参.
		{ 1185.f, 515.f },	//プレイヤー肆.
	};

	constexpr float FOOD_RADIUS		= 38.f;		//表示サイズ.
	constexpr float CAMERA_DISTANCE	= 1000.f;	//カメラの距離.

	//ゲームメインのカメラと同じ向き.
	const D3DXVECTOR3 GAME_CAMERA_POS	= { 0.f, 10.f, -5.f };	//カメラの位置.
	const D3DXVECTOR3 GAME_CAMERA_UP	= { 0.f, 0.f, 1.f };	//カメラの上方向.
	//ゲームメインのライトと同じ.
	const D3DXVECTOR3 GAME_LIGHT_DIR	= { 1.5f, 1.f, -1.f };	//ライトの向き.
	constexpr float GAME_LIGHT_POWER	= 1.f;					//ライトの強さ.
}

CWinnerResultFavoriteFood::CWinnerResultFavoriteFood()
	: m_Food()
	, m_mView()
	, m_mProj()
	, m_Light()
	, m_CameraPos()
{
	//ゲームメインと同じ向きから見るカメラ.
	D3DXVECTOR3 Dir;
	D3DXVec3Normalize(&Dir, &GAME_CAMERA_POS);
	m_CameraPos = Dir * CAMERA_DISTANCE;
	D3DXVECTOR3 Look(0.f, 0.f, 0.f);
	D3DXMatrixLookAtLH(&m_mView, &m_CameraPos, &Look, &GAME_CAMERA_UP);

	//ゲームメインと同じライト.
	m_Light.vDirection = GAME_LIGHT_DIR;
	m_Light.fIntensity = GAME_LIGHT_POWER;

	//ゲームメインで使っている食材の大きさと向きを読み込む.
	nlohmann::json SettingData;
	JsonFileIO::Load(CIngredientsmanager::GetFilePath(), SettingData);

	for (int i = 0; i < PLAYER_MAX; i++)
	{
		m_Food[i].ScreenPos	= FOOD_SCREEN_POS[i];
		m_Food[i].Radius	= FOOD_RADIUS;
		m_Food[i].IsVisible	= true;
		SetupFood(i, SettingData);
	}
}

void CWinnerResultFavoriteFood::SetLayout(int PlayerIndex, const D3DXVECTOR2& ScreenPos, float Radius)
{
	if (PlayerIndex < 0 || PlayerIndex >= PLAYER_MAX) return;
	m_Food[PlayerIndex].ScreenPos	= ScreenPos;
	m_Food[PlayerIndex].Radius		= Radius;
}

void CWinnerResultFavoriteFood::SetVisible(int PlayerIndex, bool IsVisible)
{
	if (PlayerIndex < 0 || PlayerIndex >= PLAYER_MAX) return;
	m_Food[PlayerIndex].IsVisible = IsVisible;
}

CWinnerResultFavoriteFood::~CWinnerResultFavoriteFood()
{
	//メッシュはCSpriteManagerが管理しているので参照を外すだけ.
	for (int i = 0; i < PLAYER_MAX; i++)
	{
		m_Food[i].pMesh = nullptr;
	}
}

void CWinnerResultFavoriteFood::SetupFood(int PlayerIndex, const nlohmann::json& SettingData)
{
	SFoodView& Food = m_Food[PlayerIndex];
	Food.pMesh = nullptr;

	const SPlayerResultData& Data = CResultDataManager::GetInstance()->GetPlayerData(PlayerIndex);
	//参加していない、または何も取っていないプレイヤーは表示しない.
	if (!Data.m_bActive || Data.m_FavoriteIngredient == Ingredients::none) return;

	const SFoodMesh* pFoodMesh = nullptr;
	for (const auto& FoodMesh : FOOD_MESH_TABLE)
	{
		if (FoodMesh.No == Data.m_FavoriteIngredient)
		{
			pFoodMesh = &FoodMesh;
			break;
		}
	}
	if (pFoodMesh == nullptr) return;

	CStaticObjMesh* pMesh = CSpriteManager::GetObjMesh(pFoodMesh->Mesh);
	if (pMesh == nullptr || pMesh->GetMesh().empty()) return;

	//ゲームメインと同じ大きさの比率と向き.
	D3DXVECTOR3 SizeRatio(1.f, 1.f, 1.f);
	D3DXVECTOR3 RotDeg(0.f, 0.f, 0.f);
	LoadIngredientTransform(SettingData, Data.m_FavoriteIngredient, &SizeRatio, &RotDeg);

	//モデルの範囲を求める.
	D3DXVECTOR3 Min( FLT_MAX,  FLT_MAX,  FLT_MAX);
	D3DXVECTOR3 Max(-FLT_MAX, -FLT_MAX, -FLT_MAX);
	for (const auto& Vertex : pMesh->GetMesh())
	{
		D3DXVECTOR3 Pos(
			Vertex.Pos.x * SizeRatio.x,
			Vertex.Pos.y * SizeRatio.y,
			Vertex.Pos.z * SizeRatio.z);
		D3DXVec3Minimize(&Min, &Min, &Pos);
		D3DXVec3Maximize(&Max, &Max, &Pos);
	}
	D3DXVECTOR3 Center = (Min + Max) * 0.5f;

	//中心から一番遠い頂点までの距離.
	float Radius = 0.f;
	for (const auto& Vertex : pMesh->GetMesh())
	{
		D3DXVECTOR3 Pos(
			Vertex.Pos.x * SizeRatio.x,
			Vertex.Pos.y * SizeRatio.y,
			Vertex.Pos.z * SizeRatio.z);
		D3DXVECTOR3 Diff = Pos - Center;
		float Length = D3DXVec3Length(&Diff);
		if (Length > Radius) Radius = Length;
	}
	if (Radius <= 0.f) return;

	//どの食材も同じくらいの大きさに揃える.
	float Fit = 1.f / Radius;
	Food.pMesh	= pMesh;
	Food.Scale	= SizeRatio * Fit;
	Food.Center	= Center * Fit;
	Food.Rotation = D3DXVECTOR3(
		D3DXToRadian(RotDeg.x),
		D3DXToRadian(RotDeg.y),
		D3DXToRadian(RotDeg.z));
	Food.IsShell = (Data.m_FavoriteIngredient == Ingredients::KANI || Data.m_FavoriteIngredient == Ingredients::ROBUSTER);
}

//食材の設定ファイルから大きさと向きを取り出す.
void CWinnerResultFavoriteFood::LoadIngredientTransform(const nlohmann::json& SettingData, Ingredients No,
	D3DXVECTOR3* pSize, D3DXVECTOR3* pRotDeg)
{
	if (!SettingData.contains("IngredientsSteto") || !SettingData["IngredientsSteto"].is_array()) return;

	const int Index = static_cast<int>(No);
	if (Index < 0 || Index >= static_cast<int>(SettingData["IngredientsSteto"].size())) return;
	const nlohmann::json& Setting = SettingData["IngredientsSteto"][Index];

	//大きさ.
	if (Setting.contains("大きさ") && Setting["大きさ"].is_array() && Setting["大きさ"].size() >= 3)
	{
		if (Setting["大きさ"][0].is_number()) pSize->x = Setting["大きさ"][0];
		if (Setting["大きさ"][1].is_number()) pSize->y = Setting["大きさ"][1];
		if (Setting["大きさ"][2].is_number()) pSize->z = Setting["大きさ"][2];
	}
	//向き.
	if (Setting.contains("回転") && Setting["回転"].is_array() && Setting["回転"].size() >= 3)
	{
		if (Setting["回転"][0].is_number()) pRotDeg->x = Setting["回転"][0];
		if (Setting["回転"][1].is_number()) pRotDeg->y = Setting["回転"][1];
		if (Setting["回転"][2].is_number()) pRotDeg->z = Setting["回転"][2];
	}
}

void CWinnerResultFavoriteFood::Draw()
{
	for (int i = 0; i < PLAYER_MAX; i++)
	{
		const SFoodView& Food = m_Food[i];
		if (Food.pMesh == nullptr || !Food.IsVisible) continue;

		//CStaticObjMeshと同じ順番で回転行列を作る.
		D3DXMATRIX mYaw, mPitch, mRoll, mRot;
		D3DXMatrixRotationY(&mYaw, Food.Rotation.y);
		D3DXMatrixRotationX(&mPitch, Food.Rotation.x);
		D3DXMatrixRotationZ(&mRoll, Food.Rotation.z);
		mRot = mYaw * mPitch * mRoll;

		//モデルの中心が原点に来るようにずらす.
		D3DXVECTOR3 Center = Food.Center * Food.Radius;
		D3DXVECTOR3 RotatedCenter;
		D3DXVec3TransformCoord(&RotatedCenter, &Center, &mRot);

		//原点が表示位置に映るように正射影の範囲をずらす.
		D3DXMatrixOrthoOffCenterLH(&m_mProj,
			-Food.ScreenPos.x, static_cast<float>(WND_W) - Food.ScreenPos.x,
			Food.ScreenPos.y - static_cast<float>(WND_H), Food.ScreenPos.y,
			1.f, CAMERA_DISTANCE * 2.f);

		Food.pMesh->SetPosition(-RotatedCenter);
		Food.pMesh->SetRotation(Food.Rotation);
		Food.pMesh->SetScale(Food.Scale * Food.Radius);

		//ゲーム中の煮えたときと同じ色.
		if (Food.IsShell) {
			Food.pMesh->SetLightCOLOR256({ 200,100,75 });
		}
		else {
			Food.pMesh->SetLightCOLOR256({ 110,50,2 });
		}
		Food.pMesh->SetisCOLOR(true);

		Food.pMesh->Render(m_mView, m_mProj, m_Light, m_CameraPos);
	}
}
