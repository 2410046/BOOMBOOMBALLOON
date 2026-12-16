#include "CFade.h"
#include "MathUtility.h"

//コンストラクタ
CFade::CFade()
    : m_Scale ( 0.f )
{
 //  m_Alpha = 0.f;
    //スプライトを接続
    AttachSprite(*CAssetManager::GetSprite2D(L"Fade"));
    m_vPosition = D3DXVECTOR3(0.f,0.f,0.f);
    SetScale(1.f, 1.f, 0.f);
  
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
#if 0
    ////フェードの
    constexpr float Fade_Speed = 0.1f; //進行速度

    constexpr float MaxScale = 15.f;   //最大

    D3DXVECTOR3 Pos = D3DXVECTOR3(0.f, -100.f, 0.f);
    //フェードアウト進行中(徐々に大きくなる
 
    bool m_Finish = CenterScale(Pos, m_Scale, MaxScale, 0.3f);
    //フラグを返す
    return m_Finish;
#else

    constexpr float Fade_Speed = 0.1f; //進行速度

    constexpr float MaxScale = 15.f;   //最大

    D3DXVECTOR3 Pos = D3DXVECTOR3(130.f, 200.f, 0.f);
    ////フェードアウト進行中(徐々に大きくなる

  //  bool m_Finish = CenterScale(Pos, m_Scale, MaxScale, 0.3f);
    if (CenterScale(Pos, m_Scale, MaxScale, 0.3f))
    {
        //return true;
        // スプライトの最大パターン数を取得
        const POINTS PatternMax = m_pSprite->GetPatternMax();

        //m_ID++;
       // if (m_ID % 10 == 0)
        //{
        //    int PatternCount = m_ID / 10;

        //    m_PatternNo.x = PatternCount % PatternMax.x;
        //    m_PatternNo.y = PatternCount / PatternMax.x;
        //}
        //if ((m_ID / 10) >= PatternMax.x * PatternMax.y) {
        //    m_ID = 0;
            return true;
        //}
        //	//パターン番号を設定
        m_pSprite->SetPatternNo(m_PatternNo.x, m_PatternNo.y);
    }

    return false;
#endif
}
