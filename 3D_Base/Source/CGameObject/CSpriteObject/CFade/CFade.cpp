#include "CFade.h"
#include "MathUtility.h"

//コンストラクタ
CFade::CFade()
    : m_Scale ( 0.f )
{
 //  m_Alpha = 0.f;
    //スプライトを接続
    AttachSprite(*CAssetManager::GetSprite2D(L"Fades"));
    m_vPosition = D3DXVECTOR3(0.f,0.f,0.f);
    SetScale(0.f, 0.f, 0.f);
  
}
//デストラクタ
CFade::~CFade()
{
}
//動作関数
void CFade::Update()
{
    CUIObject::Update();
}
//描画関数
void CFade::Draw()
{
    //a値を設定
  // m_pSprite->SetAlpha(m_Alpha);
    CUIObject::Draw();
}
//透明度初期化
void CFade::Reset()
{
     //m_Alpha = 0.f; 
}
//フェードアウト
bool CFade::FadeOut()
{
    ////フェードの
    constexpr float Fade_Speed = 0.1f; //進行速度

    constexpr float MaxScale = 15.f;   //最大

    D3DXVECTOR3 Pos = D3DXVECTOR3(0.f, 0.f, 0.f);
    //フェードアウト進行中(徐々に大きくなる
 
    bool m_Finish = CenterScale(Pos, m_Scale, MaxScale, 0.3f);
    //フラグを返す
    return m_Finish;

}
