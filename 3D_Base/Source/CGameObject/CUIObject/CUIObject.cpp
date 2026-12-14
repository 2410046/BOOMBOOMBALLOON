#include "CUIObject.h"
#include "MathUtility.h"
//コンストラクタ
CUIObject::CUIObject()
	: m_pSprite		( nullptr )
	, m_PatternNo	()
	, m_Alpha		( 1.f )
{
}
//デストラクタ
CUIObject::~CUIObject()
{
	//スプライトを切り離す
	DetachSprite();
}
//更新関数
void CUIObject::Update()
{
	// スプライトが接続されていない場合は更新しない
	if( m_pSprite == nullptr ){
		return;
	}
}
//描画関数
void CUIObject::Draw()
{
	// スプライトが接続されていない場合は描画しない
	if( m_pSprite == nullptr ){
		return;
	}

	//描画直前で座標や回転情報などを設定
	m_pSprite->SetPosition( m_vPosition );
	m_pSprite->SetRotation( m_vRotation );
	m_pSprite->SetScale( m_vScale );
	m_pSprite->SetAlpha(m_Alpha);
	
	//パターン番号を設定
	m_pSprite->SetPatternNo( m_PatternNo.x, m_PatternNo.y );

	// スプライトを描画
	m_pSprite->Render();
}

// カメラ付き描画処理
void CUIObject::Draw(
	const CCamera* pCamera)
{
	Draw();
}
//--------------------------------
//中心から画像のサイズを拡大する
// pos         : 座標
// m_MoveScale : 拡大率
// MaxScale    : 最大拡大率
// Speed       : 拡大速度
//------------------------------
bool CUIObject::CenterScale(
	D3DXVECTOR3 pos,float&m_MoveScale,float MaxScale,float Speed)
{
	//CSprite2D::SPRITE_STATE m_OriginalState = m_pSprite->GetSpriteState();
	//// ロゴを動かす
	//if (delta_clamp(m_MoveScale += Speed, MaxScale))
	//{
	//	return true;
	//}

	//// ロゴの拡大率を設定
	//// 拡大率
	//const float Scale = m_MoveScale;
	//constexpr float half = 2.f;
	//// 拡大時に中心を維持するための座標補正
	//D3DXVECTOR3 Pos = pos;

	//Pos.x += m_OriginalState.Disp.w * (MaxScale - Scale) / half;
	//Pos.y += m_OriginalState.Disp.h* (MaxScale - Scale) / half;

	//// 座標と拡大率を設定
	//m_vPosition = Pos;
	//m_vScale    = D3DXVECTOR3(Scale, Scale, 0.f);
	//	return false;




		    // 拡大処理
    bool Finish = delta_clamp(m_MoveScale += Speed, MaxScale);

    // 現在の拡大率
    const float Scale = m_MoveScale;

    // スプライトの表示サイズ
    CSprite2D::SPRITE_STATE OriginalState =
        m_pSprite->GetSpriteState();

    // 中心を維持するための座標補正
    D3DXVECTOR3 Pos = pos;

    Pos.x -= OriginalState.Disp.w * Scale / 2.f;
    Pos.y -= OriginalState.Disp.h * Scale / 2.f;

    // 座標と拡大率を設定
    m_vPosition = Pos;
    m_vScale = D3DXVECTOR3(Scale, Scale, 0.f);

    return Finish;
}