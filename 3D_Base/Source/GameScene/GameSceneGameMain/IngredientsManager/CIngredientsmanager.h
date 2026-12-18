#pragma once
#include "GameScene/GameSceneGameMain/Ingredients/CIngredients.h"

#include <random>//偏りのある乱数を作るのに必要


//食材のの作成、管理クラス
class CIngredientsmanager
{
private:
	static inline const std::string filePath = "Data/YASAIDate.Date";	//食材の設定ファイルのパス
	static constexpr float GuaranteedMinimumRareInterval = 15.0f*60.0f;	//最低保証レア食材が出るまでの間隔時間

public:
	//食材の設定ファイルのパスを取得.
	static const std::string& GetFilePath() { return filePath; }
	CIngredientsmanager();
	~CIngredientsmanager();
	void Update();
	void Draw(D3DXMATRIX& View, D3DXMATRIX& Proj,
		LIGHT& Light, CAMERA& Camera);

	void Create();
	void UpdateBSpherePos();
	void SetNabe(CNabe* Class) { Nabe = Class; };
	
	void AllIngredientsUpdate();
	std::vector<CIngredients*>& GetIngredients();
	float GetIngredientsliveingScore();//野菜の生存数スコアを返す
	int GetIngredientsliveing();//野菜の生存数を返す
	void SetTimu(float T) { gameTimu = T; };
private:
	void SAVE();

	void IngredientsStetoLoad(int i, CStaticObjMesh* adoresu);//野菜ステートの読み込み

	bool isWeight(const std::vector<float>& weights)const;//重みの確認
private:
	IngredientsSetting IngredientsSetting[static_cast<int>(Ingredients::MAX)];//野菜の設定
	std::vector<CIngredients*> m_pIngredients;

	CNabe* Nabe;

	std::mt19937 gen;
	std::discrete_distribution<int> Normaldist;//普通の食材の確率分布
	std::discrete_distribution<int> Raredist;//レア食材の確率分布

	std::discrete_distribution<int> Gacha;//ガチャの確率分布

	std::vector<float> GuaranteedMinimumRare;//レア確率の最低保証(出したやつが０になる)
	std::discrete_distribution<int> GuaranteedMinimumRaredist;//保証レア食材の確率分布
	float GuaranteedMinimumRareTime = 0;//保証レア確率のタイマー
	std::vector<int> GuaranteedMinimumRareIndices;//保証レア食材の出現待機列

	float TimuC;
	bool StartSettingis;//開始時の配置中
	float IngredientsSettingTimu;
	float gameTimu = 0;
	bool	RareIngredients = false;
	nlohmann::json LoadData;//読み込んだjson
};
