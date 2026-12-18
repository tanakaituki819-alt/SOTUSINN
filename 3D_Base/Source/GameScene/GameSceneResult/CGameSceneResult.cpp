#include "CGameSceneResult.h"

//お気に入り食材の列の中心からのずれと高さ、大きさ.
static constexpr float FAVORITE_FOOD_OFFSET_X = 115.f;
static constexpr float FAVORITE_FOOD_POS_Y = 515.f;
static constexpr float FAVORITE_FOOD_RADIUS = 38.f;

CGameSceneResult::CGameSceneResult(HWND Hwnd, CDirectX9* Dx9, CDirectX11* Dx11, CCamera* m_Camera)
	: CGameScene::CGameScene(Hwnd, Dx9, Dx11, m_Camera)
	, m_pResultUI(nullptr)
	, m_pController(nullptr)
{
	m_pController = new CXInput(0);
	m_pResultUI = new CResultUI();
	m_pResultUI->SetXInput(m_pController);
}

CGameSceneResult::~CGameSceneResult()
{
	SAFE_DELETE(m_pResultUI);
	SAFE_DELETE(m_pController);
}

void CGameSceneResult::Update()
{
	m_pController->Update();
	m_pResultUI->Update();

	if (m_pResultUI->IsADecided())
	{
		XAudio2::GetInstance()->AllStopBGM();
		SenenChang(enScene::GameMain, CSceneChange::TransitionType::FUSUMA, 60, 60);
		SoundHandleX SEHandle = XAudio2::GetInstance()->SEPlayHandle(XAudio2::SEList::Husuma, XAudio2::SubmixTargetType::Default, false);	//沸騰音をループ再生.
		XAudio2::GetInstance()->SetSoundVolume(SEHandle, 10.f);
		m_pResultUI->BoolInit();
	}
	else if (m_pResultUI->IsBDecided())
	{
		XAudio2::GetInstance()->AllStopBGM();
		SenenChang(enScene::PlayerSetUp, CSceneChange::TransitionType::FUSUMA, 60, 60);
		SoundHandleX SEHandle = XAudio2::GetInstance()->SEPlayHandle(XAudio2::SEList::Husumaclose, XAudio2::SubmixTargetType::Default, false);	//沸騰音をループ再生.
		XAudio2::GetInstance()->SetSoundVolume(SEHandle, 10.f);

		m_pResultUI->BoolInit();
	}

}

void CGameSceneResult::Draw()
{
	m_pDx11->SetDepth(false);	//深度テスト無効.
	m_pResultUI->Draw();
	m_pDx11->SetDepth(true);	//深度テスト有効.
}
