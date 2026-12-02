#include "CUIObject.h"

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
//中心から画像のサイズを拡大する
void CUIObject::CenterScale()
{
}
// カメラ付き描画処理
void CUIObject::Draw(
	const CCamera* pCamera)
{
	Draw();
}
