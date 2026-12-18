#include "CPlayerUI.h"

CPlayerUI::CPlayerUI()
{
	Playericon = new CUIObject();
	Playericon->AttachSprite(*CSpM::GetSprite2D(CSpMLstiImg::Img_Playericon));
	PlayerBackground = new CUIObject();
	PlayerBackground->AttachSprite(*CSpM::GetSprite2D(CSpMLstiImg::Img_PlayerBackground));
	Playerfont = new CUIObject();
	Playerfont->AttachSprite(*CSpM::GetSprite2D(CSpMLstiImg::Img_Playerfont));
	Digit0_9 = new CUIObject();
	Digit0_9->AttachSprite(*CSpM::GetSprite2D(CSpMLstiImg::Digit0_9));

	Playericon->SetScale(UIH, UIH,0);
	PlayerBackground->SetScale(UIW, UIH, 0);
	Playerfont->SetScale(UIW/2, UIH/3, 0);
	Digit0_9->SetScale( NoSize ,NoSize *1.5,0);
	


}

CPlayerUI::~CPlayerUI()
{
	SAFE_DELETE(Playericon);
	SAFE_DELETE(PlayerBackground);
	SAFE_DELETE(Playerfont);

	SAFE_DELETE(Digit0_9);

	
	
}

void CPlayerUI::Draw(int Score, int status)
{
	if (0<BIGTIME){
		BIGTIME--;
	}


	int x=0, y=0;

	//各プレイヤーのUIpos
	switch (PlayerNo)
	{
	case 0:
		m_Position = { 0,0 };
		break;
	case 1:
		m_Position = { WND_W - UIW,0 };
		break;
	case 2:
		m_Position = { 0,WND_H-UIH };
		break;
	case 3:
		m_Position = { WND_W - UIW,WND_H - UIH };
		break;
	}

	PlayerBackground->SetPosition(m_Position.x, m_Position.y, 0);
	PlayerBackground->SetPatternNo(PlayerNo, 0);
	PlayerBackground->Draw();

	Playericon->SetPosition(m_Position.x+UIW-UIH, m_Position.y,0);
	Playericon->SetPatternNo(status,PlayerNo);
	Playericon->Draw();

	Playerfont->SetPosition(m_Position.x, m_Position.y,0);
	Playerfont->SetPatternNo(0, PlayerNo);
	Playerfont->Draw();


	if (NowScore < Score) {
		NowScore += 30.0 / 60.0;
		if (NowScore > Score) {
			NowScore = Score;
		}
	}

	float S = NowScore;
	
	if (S > 999) {
		S = 999;
	}

	Digit0_9->GetSprite()->SetTopleftreferenceis(false);

	float M = 1;					//1の位から始める
	float DecimalPoint = 0;
	for (int i = 2; i >= 0; i--) {	//1 10 100
		float No = S / M;
		int N = static_cast<int>(No) % 10;
		float Frac = No - static_cast<int>(No);		//小数部分

		if (i == 2) {
			DecimalPoint = Frac;					//1の位は小数のまま回る
			
		}
		
		float MaxSize = 3.0f;	//最大の倍率
		float Size = 1.0f + (MaxSize - 1.0f) * 2.0f * (0.5f - std::abs((BIGTIME / MBIGTIME) - 0.5f));
		if (EndTimer) {
			Digit0_9->SetPatternNo(1, 1);
		}
		else {
			Digit0_9->SetPatternNo(0, N + DecimalPoint);
		}
	
		Digit0_9->SetPosition(m_Position.x + NoSize * i + NoSize / 2, m_Position.y + UIH / 2 + NoSize / 2, 0);
		Digit0_9->SetScale((NoSize)*Size, (NoSize * 1.5)*Size, 0);
		Digit0_9->Draw();

		if (N != 9) {
			DecimalPoint = 0;		//9じゃなければ上の位は回らない

		}
		M *= 10.0;
	}


	Digit0_9->GetSprite()->SetTopleftreferenceis(true);
	Digit0_9->SetScale(NoSize, NoSize * 1.5, 0);
	Digit0_9->SetPatternNo(1, 0);
	Digit0_9->SetPosition(m_Position.x + NoSize * 3, m_Position.y + UIH / 3, 0);
	Digit0_9->Draw();



}
