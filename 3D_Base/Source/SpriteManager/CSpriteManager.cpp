#include "CSpriteManager.h"
#include <algorithm>

CSpriteManager::CSpriteManager()
{
	for (int i = 0;i < static_cast <int>(enImagList::MAX);i++) {
		Sprite2D[i] = nullptr;
		Sprite3D[i] = nullptr;
		SpriteBlock[i] = nullptr;
		SpriteTriangle[i] = nullptr;
	}
	for (int i = 0;i < static_cast <int>(enMeshList::MAX);i++) {
		StaticMesh[i] = nullptr;
	}

	for (int i = 0;i < static_cast <int>(enMeshObjList::MAX);i++) {
		StaticObjMesh[i] = nullptr;
	}
}

CSpriteManager::~CSpriteManager()
{
	allDelete();


}







CSprite2D* CSpriteManager::GetSprite2D(enImagList No)
{
	int NO = static_cast<int>(No);

	SPRITE_STATE ST = CSpriteManager::GetInstance()->IMG_LIST[NO].SPRITE;
	if(CSpriteManager::GetInstance()->Sprite2D[NO]==nullptr) {
		GetInstance()->Sprite2D[NO] = new CSprite2D();
		GetInstance()->Sprite2D[NO]->Init(*(CSpriteManager::GetInstance()->Dx11),
			CSpriteManager::GetInstance()->IMG_LIST[NO].path, ST);
		if (CSpriteManager::GetInstance()->IMG_LIST[NO].centralstandards == true) {
		}
		else {
			GetInstance()->Sprite2D[NO]->SetTopleftreferenceis(true);
		}
	}
	return GetInstance()->Sprite2D[NO];
}

CSprite3D* CSpriteManager::GetSprite3D(enImagList No)
{
	int NO = static_cast<int>(No);
	SPRITE_STATE ST = { {1,1,0} ,CSpriteManager::GetInstance()->IMG_LIST[NO].SPRITE.Base,CSpriteManager::GetInstance()->IMG_LIST[NO].SPRITE.Stride };
	if (CSpriteManager::GetInstance()->Sprite3D[NO] == nullptr) {
		GetInstance()->Sprite3D[NO] = new CSprite3D();
		GetInstance()->Sprite3D[NO]->Init(*(CSpriteManager::GetInstance()->Dx11),
			CSpriteManager::GetInstance()->IMG_LIST[NO].path, ST, CSpriteManager::GetInstance()->IMG_LIST[NO].detailMapPath);

	}
	return GetInstance()->Sprite3D[NO];
}

CSpriteBlock* CSpriteManager::GetSpriteBlock(enImagList No)
{
	int NO = static_cast<int>(No);
	SPRITE_STATE ST = { {1,1,0} ,CSpriteManager::GetInstance()->IMG_LIST[NO].SPRITE.Base,CSpriteManager::GetInstance()->IMG_LIST[NO].SPRITE.Stride };
	if (CSpriteManager::GetInstance()->SpriteBlock[NO] == nullptr) {
		GetInstance()->SpriteBlock[NO] = new CSpriteBlock();
		GetInstance()->SpriteBlock[NO]->Init(*(CSpriteManager::GetInstance()->Dx11),
			CSpriteManager::GetInstance()->IMG_LIST[NO].path, ST);
	}
	return GetInstance()->SpriteBlock[NO];
}

CSpriteTriangle* CSpriteManager::GetSpriteTriangle(enImagList No)
{
	int NO = static_cast<int>(No);
	SPRITE_STATE ST = { {1,1,1} ,CSpriteManager::GetInstance()->IMG_LIST[NO].SPRITE.Base,CSpriteManager::GetInstance()->IMG_LIST[NO].SPRITE.Stride };
	if (CSpriteManager::GetInstance()->SpriteTriangle[NO] == nullptr) {
		GetInstance()->SpriteTriangle[NO] = new CSpriteTriangle();
		GetInstance()->SpriteTriangle[NO]->Init(*(CSpriteManager::GetInstance()->Dx11),
			CSpriteManager::GetInstance()->IMG_LIST[NO].path, ST);

	}




	return GetInstance()->SpriteTriangle[NO];

}

CStaticMesh* CSpriteManager::GetMesh(enMeshList No)
{
	int NO = static_cast<int>(No);
	if (CSpriteManager::GetInstance()->StaticMesh[NO] == nullptr) {
		GetInstance()->StaticMesh[NO] = new CStaticMesh();

		GetInstance()->StaticMesh[NO]->Init(*(CSpriteManager::GetInstance()->Dx9), *(CSpriteManager::GetInstance()->Dx11),
			CSpriteManager::GetInstance()->MESH_LIST[NO].path);
	}
	return GetInstance()->StaticMesh[NO];
}

CStaticObjMesh* CSpriteManager::GetObjMesh(enMeshObjList No)
{
	int NO = static_cast<int>(No);
	if (CSpriteManager::GetInstance()->StaticObjMesh[NO] == nullptr) {
		GetInstance()->StaticObjMesh[NO] = new CStaticObjMesh();
		GetInstance()->StaticObjMesh[NO]->Init(*(CSpriteManager::GetInstance()->Dx9), *(CSpriteManager::GetInstance()->Dx11),
			CSpriteManager::GetInstance()->MESH_OBJ_List[NO].path);
	}
	return GetInstance()->StaticObjMesh[NO];
}

void CSpriteManager::DeleteSprite2D(enImagList No)
{

	SAFE_DELETE(GetInstance()->Sprite2D[static_cast<int>(No)]);
}

void CSpriteManager::DeleteSprite3D(enImagList No)
{

	SAFE_DELETE(GetInstance()->Sprite3D[static_cast<int>(No)]);
}

void CSpriteManager::DeleteSpriteBlock(enImagList No)
{

	SAFE_DELETE(GetInstance()->SpriteBlock[static_cast<int>(No)]);
}

void CSpriteManager::DeleteSpriteTriangle(enImagList No)
{

	SAFE_DELETE(GetInstance()->SpriteTriangle[static_cast<int>(No)]);
}

void CSpriteManager::DeleteMesh(enMeshList No)
{
	//番号とモデルのパスを入れた変数の番号があっているか合わせる

	SAFE_DELETE(GetInstance()->StaticMesh[static_cast<int>(No)]);
}

void CSpriteManager::DeleteObjMesh(enMeshObjList No)
{

	SAFE_DELETE(GetInstance()->StaticObjMesh[static_cast<int>(No)]);
}

void CSpriteManager::AllObjMeshCreate()
{
	for (int NO = 0;NO < static_cast<int>(enMeshObjList::MAX);NO++) {
		if (CSpriteManager::GetInstance()->StaticObjMesh[NO] == nullptr) {
			GetInstance()->StaticObjMesh[NO] = new CStaticObjMesh();
			GetInstance()->StaticObjMesh[NO]->Init(*(CSpriteManager::GetInstance()->Dx9), *(CSpriteManager::GetInstance()->Dx11),
				CSpriteManager::GetInstance()->MESH_OBJ_List[NO].path);
		}
	}

}

void CSpriteManager::AllSprite2DCreate()
{
	for (int NO = 0;NO < static_cast<int>(enImagList::MAX);NO++) {

		SPRITE_STATE ST = CSpriteManager::GetInstance()->IMG_LIST[NO].SPRITE;
		if (CSpriteManager::GetInstance()->Sprite2D[NO] == nullptr) {
			GetInstance()->Sprite2D[NO] = new CSprite2D();
			GetInstance()->Sprite2D[NO]->Init(*(CSpriteManager::GetInstance()->Dx11),
				CSpriteManager::GetInstance()->IMG_LIST[NO].path, ST);

			if (CSpriteManager::GetInstance()->IMG_LIST[NO].centralstandards == true) {

			}
			else {
				GetInstance()->Sprite2D[NO]->SetTopleftreferenceis(true);
			}
		}
	}


}

void CSpriteManager::Load2D()
{
	std::vector <ImgList> Img_List;

	Img_List.push_back({ static_cast<int>(enImagList::Img_TITLE),			_T("Data\\Texture\\Title.png"),				{ {1, 1, 1}, {1280, 720}, {1280, 720} } });

	Img_List.push_back({ static_cast<int>(enImagList::Img_Fad),				_T("Data\\Texture\\IMG_Fad.png"),			{ {1, 1, 1}, {1280, 720}, {1280, 720} } });
	Img_List.push_back({ static_cast<int>(enImagList::IMG_Shutter),			_T("Data\\Texture\\IMG_Shutter.png"),		{ {1, 1, 1}, {1280, 720}, {1280, 720} } });

	//Img_List.push_back({ static_cast<int>(enImagList::Digit0_9), _T("Data\\Texture\\Digit0_9.png"), { {1, 1, 1}, {11, 1}, {1, 1} } });
	Img_List.push_back({ static_cast<int>(enImagList::Digit0_9), _T("Data\\Texture\\Number0_9.png"), { {1, 1, 1}, {2, 10}, {1, 1} } });

	

	//プレイヤーフォント.																									//初期サイズ、元画像サイズ、切り取りサイズ.
	Img_List.push_back({ static_cast<int>(enImagList::Img_Playerfont),		_T("Data\\Texture\\Playerfont.png"),		{ {1, 1, 1}, {196, 184}, {196, 184 / 4 } } });	
	//キャラクターの顔差分.
	Img_List.push_back({ static_cast<int>(enImagList::Img_Playericon),		_T("Data\\Texture\\Playericon.png"),		{ {1, 1, 1}, {384, 384}, {96, 96   } } });
	//プレイヤーバックグラウンド.
	Img_List.push_back({ static_cast<int>(enImagList::Img_PlayerBackground),_T("Data\\Texture\\PlayerBackground.png"),	{ {1, 1, 1}, {800, 600}, {800 / 4, 600 } } });
	//プレイヤー1~4までの立ち絵.
	Img_List.push_back({ static_cast<int>(enImagList::Img_Player1),			_T("Data\\Texture\\Player1.png"),			{ {1, 1, 1}, {196, 184}, {196 / 2, 184 } } });
	Img_List.push_back({ static_cast<int>(enImagList::Img_Player2),			_T("Data\\Texture\\Player2.png"),			{ {1, 1, 1}, {196, 184}, {196 / 2, 184  } } });
	Img_List.push_back({ static_cast<int>(enImagList::Img_Player3),			_T("Data\\Texture\\Player3.png"),			{ {1, 1, 1}, {196, 184}, {196 / 2, 184  } } });
	Img_List.push_back({ static_cast<int>(enImagList::Img_Player4),			_T("Data\\Texture\\Player4.png"),			{ {1, 1, 1}, {196, 184}, {196 / 2, 184  } } });
	//コントローラー.
	Img_List.push_back({ static_cast<int>(enImagList::Img_controller),		_T("Data\\Texture\\controller.png"),		{ {1, 1, 1}, {640, 360}, {640, 360 } } });
	//和室の背景.
	Img_List.push_back({ static_cast<int>(enImagList::Img_BackGround),		_T("Data\\Texture\\BackGround.png"),		{ {1, 1, 1}, {1920, 1080}, {1920, 1080 } } });
	//文字の表示.
	Img_List.push_back({ static_cast<int>(enImagList::Img_Text),			_T("Data\\Texture\\Text.png"),				{ {1, 1, 1}, {360, 600}, {360, 600 / 6 } } });
	//いただきます用の手.
	Img_List.push_back({ static_cast<int>(enImagList::Img_Hand),			_T("Data\\Texture\\Hand.png"),				{ {1, 1, 1}, {130, 400}, {130, 400 / 2 } } });
	//巻物UI.
	Img_List.push_back({ static_cast<int>(enImagList::Img_Scroll),			_T("Data\\Texture\\Scroll.png"),			{ {1, 1, 1}, {600, 200}, {600, 200 } }, true});
	Img_List.push_back({ static_cast<int>(enImagList::Img_Scroll2),			_T("Data\\Texture\\Scroll2.png"),			{ {1, 1, 1}, {600, 200}, {600, 200 } }, true});
	Img_List.push_back({ static_cast<int>(enImagList::Img_Xbox),			_T("Data\\Texture\\Cusoru.png"),			{ {1, 1, 1}, {1, 1}, {1, 1 } },true });
	Img_List.push_back({ static_cast<int>(enImagList::Img_Cusoru),			_T("Data\\Texture\\Cusoru.png"),			{ {1, 1, 1}, {1, 1}, {1, 1 } },true });
	//白い画像.
	Img_List.push_back({ static_cast<int>(enImagList::Img_WhiteBack),		_T("Data\\Texture\\WhiteBack.png"),			{ {1, 1, 1}, {1280, 720}, {1280, 720 } } });
	//テキストフレーム.
	Img_List.push_back({ static_cast<int>(enImagList::Img_TextFrame),		_T("Data\\Texture\\TextFrame.png"),			{ {1, 1, 1}, {500, 200}, {500, 200 } },true });
	Img_List.push_back({ static_cast<int>(enImagList::Img_SelectionFrame),	_T("Data\\Texture\\SelectionFrame.png"),	{ {1, 1, 1}, {500, 200}, {500, 200 } },true });

	Img_List.push_back({ static_cast<int>(enImagList::Img_Xbox),			_T("Data\\Texture\\Cusoru.png"),			{ {1, 1, 1}, {1, 1}, {1, 1 } },true });
	Img_List.push_back({ static_cast<int>(enImagList::Img_Cusoru),			_T("Data\\Texture\\Cusoru.png"),			{ {1, 1, 1}, {1, 1}, {1, 1 } },true });
	//箸休め中文字画像.
	Img_List.push_back({ static_cast<int>(enImagList::Img_Pause),			_T("Data\\Texture\\Pause.png"),				{ {1, 1, 1}, {273, 75}, {273, 75} }});
	//箸休め中の選択肢の画像.
	Img_List.push_back({ static_cast<int>(enImagList::IMG_PauseOptions),	_T("Data\\Texture\\PauseOptions2.png"),		{ {1, 1, 1}, {490, 160}, {490, 160/2} } });

	Img_List.push_back({ static_cast<int>(enImagList::Img_Water),			_T("Data\\Texture\\water.png"),				{ {1, 1, 1}, {1, 1}, {1, 1 } },true,_T("Data\\Texture\\Noise.png") });
	//タイマー
	Img_List.push_back({ static_cast<int>(enImagList::Img_RED),				_T("Data\\Texture\\RED.png"),				{ {1, 1, 1}, {3, 1}, {1, 1 } },true });
	Img_List.push_back({ static_cast<int>(enImagList::Img_Timer),			_T("Data\\Texture\\Timer.png"),				{ {1, 1, 1}, {1, 1}, {1, 1 } },true });
	
	//あっぱれの画像
	Img_List.push_back({ static_cast<int>(enImagList::IMG_WinnerText),		_T("Data\\Texture\\Winner.png"),			{ {1, 1, 1}, {260, 67},  {260, 67}} });
	//ボタン.
	Img_List.push_back({ static_cast<int>(enImagList::Img_ButtonPush),		_T("Data\\Texture\\ButtonPush.png"),		{ {1, 1, 1}, {544, 1904}, {544, 1904 / 3 } }, true});
	//ボタン2.
	Img_List.push_back({ static_cast<int>(enImagList::Img_ButtonPush2),		_T("Data\\Texture\\ButtonPush2.png"),		{ {1, 1, 1}, {896, 1178}, {896, 1178 / 2 } }, true});
	//勝利者テキスト.
	Img_List.push_back({ static_cast<int>(enImagList::IMG_WinnerText),		_T("Data\\Texture\\Winner.png"),			{ {1, 1, 1}, {260, 67}, {260, 67}} });
	//プレイヤーの色付きフォント.
	Img_List.push_back({ static_cast<int>(enImagList::IMG_WinnerFont),		_T("Data\\Texture\\WinnerFont.png"),		{ {1, 1, 1}, {226, 237}, {226, 237/4}} });
	//タイトル背景.
	Img_List.push_back({ static_cast<int>(enImagList::Img_TitleBackground),	_T("Data\\Texture\\Title.png"),				{ {1, 1, 1}, {539, 247}, {539, 247}} });
	//タイトルテキスト.
	Img_List.push_back({ static_cast<int>(enImagList::Img_TitleText),		_T("Data\\Texture\\TitleText.png"),			{ {1, 1, 1}, {650, 300}, {650, 300/3}} });
	Img_List.push_back({ static_cast<int>(enImagList::Img_TitleText2),		_T("Data\\Texture\\TitleText2.png"),		{ {1, 1, 1}, {650, 400}, {650, 400/4}} });
	//タイトル鍋.
	Img_List.push_back({ static_cast<int>(enImagList::Img_TitleNabe),		_T("Data\\Texture\\TitleNabe.png"),			{ {1, 1, 1}, {433, 577}, {433, 577}} });
	// タイトルの割りばし.

	Img_List.push_back({ static_cast<int>(enImagList::IMG_TitleWaribashi),	_T("Data\\Texture\\waribashi.png"),			{ {1, 1, 1}, {500, 500}, {500, 500}} });
	//赤色の巻物.
	Img_List.push_back({ static_cast<int>(enImagList::Img_ScrollRed),		_T("Data\\Texture\\ScrollRed.png"),			{ {1, 1, 1}, {780, 320}, {780, 320}} });

	Img_List.push_back({ static_cast<int>(enImagList::IMG_TitleWaribashi),		_T("Data\\Texture\\waribashi.png"),		{ {1, 1, 1}, {500, 500}, {500, 500}} });
	//メダル
	Img_List.push_back({ static_cast<int>(enImagList::IMG_Medal),		_T("Data\\Texture\\medal.png"),		{ {1, 1, 1}, {5692, 3200}, {5692/3, 3200}} });
	//全体リザルトで使用する文字
	Img_List.push_back({ static_cast<int>(enImagList::IMG_ResultFont),		_T("Data\\Texture\\ResultFont.png"),		{ {1, 1, 1}, {325, 240}, {325, 240/4}} });
	//全体リザルトで使用する文字
	Img_List.push_back({ static_cast<int>(enImagList::IMG_ReStart),		_T("Data\\Texture\\ReStart.png"),		{ {1, 1, 1}, {283, 200}, {283, 200/2}} });

	//平行四辺形
	Img_List.push_back({ static_cast<int>(enImagList::IMG_Para),		_T("Data\\Texture\\Parallelogram.png"),		{ {1, 1, 1}, {150,500}, {150, 500/2}} });
	//角丸四角形
	Img_List.push_back({ static_cast<int>(enImagList::IMG_RoundRect),		_T("Data\\Texture\\RoundedRectangle.png"),		{ {1, 1, 1}, {140, 140}, {140, 140}} });


	Img_List.push_back({ static_cast<int>(enImagList::Img_GameMainGround),	_T("Data\\Texture\\Desk.png"),		{ {1, 1, 1}, {900, 637}, {900, 637}} });
	//ふすま
	Img_List.push_back({ static_cast<int>(enImagList::IMG_FUSUMA),		_T("Data\\Texture\\husuma.png"),		{ {1, 1, 1}, {1, 1}, {0.5, 1}} });
	
	//Img_List.push_back({ static_cast<int>(enImagList::IMG_FUSUMA),		_T("Data\\Texture\\Hand.png"),		{ {1, 1, 1}, {1, 1}, {0.5, 1}} });
	
	//ゲージ.
	Img_List.push_back({ static_cast<int>(enImagList::IMG_Gage),		_T("Data\\Texture\\Gauge.png"),		{ {1, 1, 1}, {300, 400}, {300, 400/4}} });

	//お気に入り食材の文字.
	Img_List.push_back({ static_cast<int>(enImagList::IMG_FavoriteFont),	_T("Data\\Texture\\FavoriteFont.png"),	{ {1, 1, 1}, {420, 80}, {420, 80}} });
	
	//銅の称号フォント.
	Img_List.push_back({ static_cast<int>(enImagList::IMG_BronzeFonst),	_T("Data\\Texture\\Bronze.png"),{{1,1,1},{500,950},{500,950 / 19}} });
	//銀の称号フォント.
	Img_List.push_back({ static_cast<int>(enImagList::IMG_SilverFonst),	_T("Data\\Texture\\Silver.png"),{{1,1,1},{500,650},{500,650 / 13}} });
	//金の称号フォント.
	Img_List.push_back({ static_cast<int>(enImagList::IMG_GoldFonst),	_T("Data\\Texture\\Gold.png"),{{1,1,1},{500,750},{500,750 / 15}} });
	//虹の称号フォント.
	Img_List.push_back({ static_cast<int>(enImagList::IMG_RainbowFonst),	_T("Data\\Texture\\rainbow.png"),{{1,1,1},{500,50},{500,50}} });
	//木札.
	Img_List.push_back({ static_cast<int>(enImagList::IMG_WoodenTag),	_T("Data\\Texture\\Woodentag.png"),{{1,1,1},{577,212},{577,212}} });
	//連打対決の「対」の文字.(上段:対 下段:VS)
	Img_List.push_back({ static_cast<int>(enImagList::IMG_VsFont),		_T("Data\\Texture\\Vs.png"),{{1,1,1},{50,99},{50,99 / 2}} });

	Img_List.push_back({ static_cast<int>(enImagList::IMG_WoodenTag),	_T("Data\\Texture\\Woodentag.png"),{{1,1,1},{577,212},{577,212}} });
	//献立画像.
	Img_List.push_back({ static_cast<int>(enImagList::IMG_KONDATE),	_T("Data\\Texture\\Menu.png"),{{1,1,1},{1,1},{0.5,0.5}} });



	std::sort(Img_List.begin(), Img_List.end(), [](const auto& a, const auto& b) {
		return a.listNo < b.listNo;
		});
	for (int i = 0;i < Img_List.size();i++) {
		IMG_LIST[Img_List[i].listNo] = Img_List[i];
	}
}

void CSpriteManager::Load3D()
{
	std::vector <StaticMeshList> MeshList;

	//Mehshも
	MeshList.push_back({ static_cast<int>(enMeshList::Sphere),_T("Data\\Collision\\Sphere.x") });
	std::sort(MeshList.begin(), MeshList.end(), [](const auto& a, const auto& b) {
		return a.listNo < b.listNo;
		});
	for (int i = 0;i < MeshList.size();i++) {
		MESH_LIST[MeshList[i].listNo] = MeshList[i];
	}


	std::vector<StaticMeshList>MeshObjList;
	//オブジェファイルの読み込み

	MeshObjList.push_back({ static_cast<int>(enMeshObjList::NABE),_T("Data\\Mesh\\Obj\\NABE\\NABE.obj") });

	//
	MeshObjList.push_back({ static_cast<int>(enMeshObjList::S_NIKU),_T("Data\\Mesh\\Obj\\Syokuzai\\NIKU\\NIKU.obj") });
	MeshObjList.push_back({ static_cast<int>(enMeshObjList::S_NINZIN),_T("Data\\Mesh\\Obj\\Syokuzai\\NINZIN\\NINZIN.obj") });
	MeshObjList.push_back({ static_cast<int>(enMeshObjList::S_DAIKON),_T("Data\\Mesh\\Obj\\Syokuzai\\DAIKON\\DAIKON.obj") });


	MeshObjList.push_back({ static_cast<int>(enMeshObjList::S_ENOKI),_T("Data\\Mesh\\Obj\\Syokuzai\\ENOKI\\ENOKI.obj") });
	MeshObjList.push_back({ static_cast<int>(enMeshObjList::S_HAKUSAI1),_T("Data\\Mesh\\Obj\\Syokuzai\\HAKUSAI1\\HAKUSAI.obj") });
	MeshObjList.push_back({ static_cast<int>(enMeshObjList::S_HAKUSAI2),_T("Data\\Mesh\\Obj\\Syokuzai\\HAKUSAI2\\HAKUSAI.obj") });
	MeshObjList.push_back({ static_cast<int>(enMeshObjList::S_KANI),_T("Data\\Mesh\\Obj\\Syokuzai\\KANI\\Untitled.obj") });

	MeshObjList.push_back({ static_cast<int>(enMeshObjList::S_KUMANOTE),_T("Data\\Mesh\\Obj\\Syokuzai\\KUMANOTE\\KUMANOTE.obj") });
	MeshObjList.push_back({ static_cast<int>(enMeshObjList::S_NEGI),_T("Data\\Mesh\\Obj\\Syokuzai\\NEGI\\NEGI.obj") });
	MeshObjList.push_back({ static_cast<int>(enMeshObjList::S_ROBUSTER),_T("Data\\Mesh\\Obj\\Syokuzai\\ROBUSTER\\ROBUSTER.obj") });

	MeshObjList.push_back({ static_cast<int>(enMeshObjList::S_SAKANA),_T("Data\\Mesh\\Obj\\Syokuzai\\SAKANA\\SAKANA.obj") });
	MeshObjList.push_back({ static_cast<int>(enMeshObjList::S_SITAKE),_T("Data\\Mesh\\Obj\\Syokuzai\\SITAKE\\Untitled.obj") });
	MeshObjList.push_back({ static_cast<int>(enMeshObjList::S_TAI),_T("Data\\Mesh\\Obj\\Syokuzai\\TAI\\TAI.obj") });
	MeshObjList.push_back({ static_cast<int>(enMeshObjList::S_TARA),_T("Data\\Mesh\\Obj\\Syokuzai\\TARA\\TARA.obj") });
	MeshObjList.push_back({ static_cast<int>(enMeshObjList::S_TOUHU),_T("Data\\Mesh\\Obj\\Syokuzai\\TOUHU\\TOUHU.obj") });
	MeshObjList.push_back({ static_cast<int>(enMeshObjList::S_UINNER),_T("Data\\Mesh\\Obj\\Syokuzai\\UINNER\\UINNER.obj") });


	MeshObjList.push_back({ static_cast<int>(enMeshObjList::Chopsticks),_T("Data\\Mesh\\Obj\\Chopsticks\\HaSi.obj") });
	MeshObjList.push_back({ static_cast<int>(enMeshObjList::Chopsticks2),_T("Data\\Mesh\\Obj\\Chopsticks\\Chopsticks.obj") });
	MeshObjList.push_back({ static_cast<int>(enMeshObjList::ElectricHotPlate),_T("Data\\Mesh\\Obj\\ElectricHotPlate\\ElectricHotPlate.obj") });


	std::sort(MeshObjList.begin(), MeshObjList.end(), [](const auto& a, const auto& b) {
		return a.listNo < b.listNo;
		});
	for (int i = 0;i < MeshObjList.size();i++) {
		MESH_OBJ_List[MeshObjList[i].listNo] = MeshObjList[i];
	}



}

void CSpriteManager::allDelete()
{
	for (int i = 0;i < static_cast <int>(enImagList::MAX);i++) {
		SAFE_DELETE(Sprite2D[i]);
		SAFE_DELETE(Sprite3D[i]);
		SAFE_DELETE(SpriteBlock[i]);
		SAFE_DELETE(SpriteTriangle[i]);
	}
	for (int i = 0;i < static_cast <int>(enMeshList::MAX);i++) {
		SAFE_DELETE(StaticMesh[i]);
	}
	for (int i = 0;i < static_cast <int>(enMeshObjList::MAX);i++) {
		SAFE_DELETE(StaticObjMesh[i]);
	}
}



bool CSpriteManager::Load(CDirectX11& pDx11, CDirectX9& pDx9)
{
	Dx11 = &pDx11;
	Dx9 = &pDx9;
	//画像サイズとpinの場所登録
	Load2D();
	Load3D();


	

	return true;
}
