#include "Game/CGame.h"
#include "CGameSceneGameMain.h"
#include "ResultDataManager/CResultDataManager.h"


CGameSceneGameMain::CGameSceneGameMain(HWND Hwnd, CDirectX9* Dx9, CDirectX11* Dx11, CCamera* m_Camera)
:CGameScene::CGameScene(Hwnd, Dx9, Dx11, m_Camera)
	, m_pGround				( nullptr )
	, m_pPlayer				(  )
	, m_pCollisionManager	()
	, m_pPauseUI			( nullptr )
	, m_Pause				( false )

{
	//カメラ座標.
	m_pCamera->SetPosition(D3DXVECTOR3(0.f, 10.f, -5.f));
	m_pCamera->SetLookPosition(D3DXVECTOR3(0.f, 0.f, 0.f));
	m_pCamera->SetUpVec(D3DXVECTOR3(0.f, 0.f,1.0f ));//前が上

	//ライト情報.
	m_Light.vDirection = D3DXVECTOR3(1.5f,1.f, -1.f);	// ライト方向.
	m_Light.fIntensity = 1;//	ライトパワー

	m_pGround = new CNabe();

	m_pElectricHotPlate = new CStaticMeshObjObject();
	m_pElectricHotPlate->AttachMesh(*CSpriteManager::GetObjMesh(CSpriteManager::enMeshObjList::ElectricHotPlate));
	m_pElectricHotPlate->SetPosition(D3DXVECTOR3(0.f, -4.8f, 1.3f));
	m_pElectricHotPlate->SetRotation(0, 0, D3DXToRadian(0));
	m_pElectricHotPlate->SetScale(-45.f, 37.f, 37.f);
	m_pElectricHotPlate->GetMesh()->SetEnableOutline(false);
	m_pStaticMeshBSphere = CSpriteManager::GetMesh(CSpriteManager::enMeshList::Sphere);
	m_pBackGround = CSpriteManager::GetSprite3D(CSpriteManager::enImagList::Img_GameMainGround);
	m_pBackGround->SetScale(D3DXVECTOR3{ 100, 100, 100 });

	m_pBackGround->SetRotation({ D3DXToRadian(90), D3DXToRadian(0), D3DXToRadian(0) });
	m_pCing = new CIngredients();

	//当たり判定クラス.
	m_pCollisionManager = new CCollisionManager();

	//連打対決UIの生成と当たり判定クラスへのセット.
	m_pButtonMashBattleUI = new CButtonMashBattleUI();
	m_pCollisionManager->SetButtonMashBattleUI(m_pButtonMashBattleUI);

	//ポーズUIの生成とコントローラーをセット.
	m_pPauseUI = new CPauseUI();

	m_pCIngredientsM = new CIngredientsmanager();
	m_pCIngredientsM->SetNabe(m_pGround);

	m_pTimer = new CTimer();
	m_pTimer->SetTime(90* 60);
	m_pCollisionManager->SetIngredients(*m_pCIngredientsM);		//具材マネージャーセット

	SoundHandleX BGMHandle = XAudio2::GetInstance()->BGMPlayHandle(XAudio2::BGMList::GameMain);
	XAudio2::GetInstance()->SetSoundVolume(BGMHandle, 0.7f);
	SoundHandleX SEHandle = XAudio2::GetInstance()->SEPlayHandle(XAudio2::SEList::Boiling, XAudio2::SubmixTargetType::Reverb, true);	//沸騰音をループ再生.
	XAudio2::GetInstance()->SetSoundVolume(SEHandle, 1.5f);

	m_pGameEndText = CSpriteManager::GetSprite2D(CSpriteManager::enImagList::Img_TitleText2);
	m_pGameEndText->SetPatternNo(0, 3);
	m_pGameEndText->SetPosition({ 160.f,240.f,0.f });
	m_pGameEndText->SetScale({ 1000.f,270.f,1.5f });

	m_IngredientsGetEffectManager = new IngredientsGetEffectManager();

	m_pGameStartIntro = new GameStartIntro();
}

CGameSceneGameMain::~CGameSceneGameMain()
{
	Effect::StopAll();
	Effect2D::StopAll();
	SAFE_DELETE(m_pTimer);
	SAFE_DELETE(m_pPauseUI);
	SAFE_DELETE(m_pButtonMashBattleUI);
	SAFE_DELETE(m_pCollisionManager);

	SAFE_DELETE(m_pGround);

	SAFE_DELETE(m_IngredientsGetEffectManager);
	
}

void CGameSceneGameMain::StartFinalSetup()
{
	for (int i = 0;i < PlayerMax;i++) {
		if (m_pPlayer[i] != nullptr) {
			m_pPlayer[i]->SetXInput(CONTROLA[i]);
			m_pPlayer[i]->SetPlayerNo(i);
			m_pPlayer[i]->SetIngredientsGetEffectManager(m_IngredientsGetEffectManager);
			//初期化.
			m_pPlayer[i]->ResetGameData();
		}
	}
	for (int i = 0; i < PlayerMax; i++) {
		m_pCollisionManager->SetPlyaer(*m_pPlayer[i], i);	//プレイヤー数分セット.
	}
	m_pPauseUI->SetXInput(CONTROLA[0]);
}

void CGameSceneGameMain::Update()
{
	m_pGameStartIntro->Update();
	if (!m_pGameStartIntro->GetEnd()) {

		m_pCIngredientsM->SetTimu(m_pTimer->GetTimu());
		m_pCIngredientsM->Update();


		UpdateBSpherePos();
	
		return;
	}

	for (int i = 0;i < PlayerMax;i++) {
		CONTROLA[i]->Update();
	}
	m_pCollisionManager->Update();
	//1Pがスタートボタンをしたらポーズ.
	if (CONTROLA[0]->IsDown(CXInput::START, true))
	{
		m_Pause = !m_Pause;
		if (m_Pause)
		{
			m_pPauseUI->OpenInit();
		}
	}
	
	//ポーズ中
	if (m_Pause)
	{
		m_pPauseUI->Update();
		
		if (m_pPauseUI->IsDecided())
		{
			if (m_pPauseUI->GetSelect() == CPauseUI::enSelect::ReturnToTitle)
			{
				//タイトルに戻る
				SenenChang(enScene::Title, CSceneChange::TransitionType::Fade, 60, 60);
				m_Pause = false;
			}
			else
			{
				//ゲームに戻る.
				m_Pause = false;
				m_pPauseUI->CloseInit();
			}
		}
		return;	//次に行かないように.
	}

	m_pGround->Update();

	m_IngredientsGetEffectManager->Update();

	//連打対決の更新.
	m_pButtonMashBattleUI->Update();

	if(!m_IsEnd){
		for (int i = 0;i < PlayerMax;i++) {
			if (m_pPlayer[i] != nullptr) {
				m_pPlayer[i]->Update();
			}
		}
	}
	m_pCIngredientsM->SetTimu(m_pTimer->GetTimu());
	m_pCIngredientsM->Update();
	//タイマーが0秒になっているかつ鍋に残った具材が0になるまたは、強制終了タイマーが45秒経過したら.
	if (m_pTimer->GetTimu()<=0 && m_pCIngredientsM->GetIngredientsliveing() <=0 || m_EndTimer >= 60 * 45)
	{
		m_IsEnd = true;	//ゲーム終了フラグを立てる.
		XAudio2::GetInstance()->AllStopBGM();
		//リザルトで使う結果を保存.
		CResultDataManager::GetInstance()->CaptureFromPlayers(m_pPlayer);
	}
	if (m_IsEnd) {
		m_SceneChangeTimer++;	//シーン切り替えタイマーを増加する.
		if (m_SceneChangeTimer >= 60 * 4) {
			XAudio2::GetInstance()->AllStopSE();
			SenenChang(enScene::WinnnerResult, CSceneChange::TransitionType::FUSUMA, 90, 180,60);
			SoundHandleX SEHandle = XAudio2::GetInstance()->SEPlayHandle(XAudio2::SEList::Husumaclose, XAudio2::SubmixTargetType::Default, false);	//沸騰音をループ再生.
			XAudio2::GetInstance()->SetSoundVolume(SEHandle, 10.f);
		}
	}
	//ゲームタイマーが0秒になった.
	if (m_pTimer->GetTimu() <= 0) {
		m_EndTimer++;	//強制終了タイマーを増加する.

		for (int i = 0;i < PlayerMax;i++) {
			if (m_pPlayer[i] != nullptr) {
				m_pPlayer[i]->EndTimer();
			}
		}

	}

	////エフェクト制御
	static ::EsHandle handle = -1;


	if (GetAsyncKeyState('C') & 0x0001) {
		static ::EsHandle handle = -1;
		handle=Effect::Play(EFE::KANSEI,D3DXVECTOR3(0.f, 0.f, 0.f));
	}
	if (GetAsyncKeyState('Z') & 0x0001) {
		XAudio2::GetInstance()->AllStopBGM();
		//リザルトで使う結果を保存.
		CResultDataManager::GetInstance()->CaptureFromPlayers(m_pPlayer);
		SenenChang(enScene::WinnnerResult, CSceneChange::TransitionType::FUSUMA, 30, 120);
		SoundHandleX SEHandle = XAudio2::GetInstance()->SEPlayHandle(XAudio2::SEList::Husuma, XAudio2::SubmixTargetType::Default, false);	//沸騰音をループ再生.
		XAudio2::GetInstance()->SetSoundVolume(SEHandle, 10.f);

	}
	m_pTimer->Update();
	
	UpdateBSpherePos();

	CheckCollision();

}

void CGameSceneGameMain::Draw()
{
	m_pCamera->Cmera();
	Projection();

	//背景
	m_pDx11->SetDepth(false);


	m_pBackGround->Render(m_pCamera->GetView(), m_mProj);

	m_pDx11->SetDepth(true);


	m_pGround->Draw(m_pCamera->GetView(), m_mProj, m_Light, m_pCamera->GetCamera());
	
	m_pElectricHotPlate->Draw(m_pCamera->GetView(), m_mProj, m_Light, m_pCamera->GetCamera());

	m_pCIngredientsM->Draw(m_pCamera->GetView(), m_mProj, m_Light, m_pCamera->GetCamera());

	m_pGround->DrawWater(m_pCamera->GetView(), m_mProj);
	for (int i = 0;i < PlayerMax;i++) {
		if (m_pPlayer[i] != nullptr) {
		m_pPlayer[i]->Draw(m_pCamera->GetView(), m_mProj, m_Light, m_pCamera->GetCamera());
		}

	}
	Effect::GetInstance()->Draw(m_pCamera->GetView(), m_mProj, m_Light, m_pCamera->GetCamera());

	m_pDx11->SetDepth(false);
	for (int i = 0;i < PlayerMax;i++) {
		if (m_pPlayer[i] != nullptr) {
		m_pPlayer[i]->DrawUI();
		}
		
	}

	m_IngredientsGetEffectManager->Draw(m_pCamera->GetView(), m_mProj);
	m_pTimer->Draw();

	//連打対決中なら、対象の具材の真上にゲージを描画する.
	m_pButtonMashBattleUI->UpdateScreenPosition(m_pCamera->GetView(), m_mProj);
	m_pButtonMashBattleUI->Draw();

	Effect2D::GetInstance()->Draw();
	//ポーズ
	if (m_Pause)
	{
		m_pPauseUI->Draw();
	}
	//ゲーム終了時のテキスト描画.
	if (m_IsEnd) {
		m_pGameEndText->Render();
	}
	m_pGameStartIntro->Draw();
	m_pDx11->SetDepth(true);



}

void CGameSceneGameMain::PlayerControllerSet(CXInput** Xinput, CPlayer** player)
{
	for (int i = 0;i < PlayerMax;i++) {
		CONTROLA[i] = Xinput[i];
		m_pPlayer[i] = player[i];
	}
}

void CGameSceneGameMain::UpdateBSpherePos()
{
	//当たり判定の中心座標を更新する.
	//m_pPlayer->UpdateBSpherePos();
	m_pCIngredientsM->UpdateBSpherePos();
}

void CGameSceneGameMain::CheckCollision()
{

}
