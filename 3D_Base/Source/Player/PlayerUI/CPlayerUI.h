#pragma once

#include <GameObject/UIObject/CUIObject.h>

class CPlayerUI
{
private:
	static constexpr int UIH = 95;
	static constexpr int UIW = 255;
	static constexpr int NoSize = 40;
	static constexpr int MBIGTIME = 60*0.5;
public:
	CPlayerUI();
	~CPlayerUI();
	
	void reset() {
		NowScore = 0;
		BIGTIME = 0;
		EndTimer = false;
	}
	void SetPlayerNo(int No) { PlayerNo = No; }
	void Draw(int Score, int status);
	D3DXVECTOR2 GetPosition() { return m_Position; }
	float GetUIW() { return UIW; }
	float GetUIH() { return UIH; }
	void addScore() { if (BIGTIME==0) { BIGTIME = MBIGTIME; } }
	void Endtimer() { EndTimer = true; }
private:
	CUIObject* Playericon;
	CUIObject* PlayerBackground;
	CUIObject* Playerfont;
	CUIObject* Digit0_9;
	int PlayerNo;
	D3DXVECTOR2 m_Position;
	 float NowScore=0;
	 float BIGTIME = 0;
	 bool EndTimer = false;
};

