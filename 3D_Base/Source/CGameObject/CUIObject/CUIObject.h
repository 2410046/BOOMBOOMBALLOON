#pragma once
#include "CGameObject.h"
#include "Asset/Sprite/Sprite2D/CSprite2D.h"
#include <algorithm>

/************************************************************
*	UIオブジェクトクラス.
*   スプライト2Dを使用するUIクラス
**/
class CUIObject
	: public CGameObject
{
public:
    // コンストラクタ
    CUIObject();

    // デストラクタ
    virtual ~CUIObject() override;

    // 更新処理
    virtual void Update() override;

    // 描画処理
    virtual void Draw();

    // スプライトを接続
    void AttachSprite(CSprite2D& pSprite)
    {
        m_pSprite = &pSprite;
    }

    // スプライトを切り離す
    void DetachSprite()
    {
        m_pSprite = nullptr;
    }

    // パターン番号を設定
    void SetPatternNo(SHORT x, SHORT y)
    {
        m_PatternNo.x = x;
        m_PatternNo.y = y;
    }

    // 透明度を設定
    void SetAlpha(float alpha)
    {
        m_Alpha = alpha;
    }
    //--------------------------------
    //中心から画像のサイズを拡大する
    // pos         : 座標
    // m_MoveScale : 拡大率
    // MaxScale    : 最大拡大率
    // Speed       : 拡大速度
    //------------------------------
    bool CenterScale(
        D3DXVECTOR3 pos, float& m_MoveScale,
        float MaxScale, float Speed = 0.01f);
protected:
	//CGameObjectから継承した関数
    //カメラを使用した描画処理を禁止
	//final : これ以降はoverrideさせない
	void Draw(const CCamera* pCamera) override final;
protected:
	CSprite2D*	m_pSprite;      //スプライト2D
	POINTS		m_PatternNo;	//パターン番号(マス目)
	float       m_Alpha;        //透明度
};
