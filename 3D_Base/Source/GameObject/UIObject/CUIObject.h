#pragma once


#include "GameObject/CGameObject.h"



/************************************************************
*	UIオブジェクトクラス.
**/
class CUIObject
	: public CGameObject
{
public:
	CUIObject();
	virtual ~CUIObject() override;

	//CGameObjectで純粋仮想関数の宣言がされてるのでこちらで定義を書く.
	virtual void Update() override;
	//CUIObjectで宣言した関数で、以降はこれをoverrideさせる.
	virtual void Draw();

	//スプライトを接続する.
	void AttachSprite( CSprite2D& pSprite ){
		m_pSprite = &pSprite;
	}
	//スプライトを切り離す.
	void DetachSprite(){
		m_pSprite = nullptr;
	}
	CSprite2D* GetSprite() { return m_pSprite; }

	//パターン番号を設定.
	void SetPatternNo(float x, float y) {
		m_PatternNo.x = x;
		m_PatternNo.y = y;
	}
	CSprite2D* m_pSprite;
protected:
	//CGameObjectから継承した関数.
	//final これ以降はoverrideさせない.
	void Draw(D3DXMATRIX& View, D3DXMATRIX& Proj,
			LIGHT& Light, CAMERA& Camera) override final;

protected:
	
	
	D3DXVECTOR2		m_PatternNo;	//パターン番号(マス目).
};
