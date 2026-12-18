#include "CFade.h"
#include "MathUtility.h"

//コンストラクタ
CFade::CFade()
    : m_Scale ( 0.f )
{
   m_Alpha = 0.f;
  // m_Count = 2.0f;
  m_Count = 0.0f;
    //スプライトを接続
    AttachSprite(*CAssetManager::GetSprite2D(L"Fade"));
    m_vPosition = D3DXVECTOR3(0.f,-200.f,0.f);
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
//アイリスイン
bool CFade::IrisIn()
{
    m_Alpha = 1.f;

    // 縮小速度
    constexpr float IrisSpeed = 0.02f;

    // ウサギの穴を縮小

    if (delta_clamp(m_Count += IrisSpeed, 2.f))
    {
         return true;
    }

    // 縮小率をスプライトに設定
    m_pSprite->SetIrisScale(m_Count);

    return false;

}
//アイリスアウト
bool CFade::IrisOut()
{
    //m_Alpha = 1.f;

    //// 縮小速度
    //constexpr float IrisSpeed = 0.01f;

    //if (delta_clamp(m_Count -= IrisSpeed, 0.f))
    //{
        //m_Count = 0.0f;
        //m_pSprite->SetIrisScale(m_Count);
    //    return true;
    //}
    //// 縮小率をスプライトに設定
    //m_pSprite->SetIrisScale(m_Count);

    //return false;






    m_Alpha = 1.f;

    constexpr float IrisSpeed = 0.01f;

    // ウサギの穴を縮小
    m_Count -= IrisSpeed;
    
    if (m_Count <= 0.0f)
    {
        m_Count = 0.0f;
        m_pSprite->SetIrisScale(m_Count);
        return true;
    }

    // 縮小率をスプライトに設定
    m_pSprite->SetIrisScale(m_Count);

    return false;

}
