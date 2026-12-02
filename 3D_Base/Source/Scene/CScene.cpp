#include "CScene.h"

CScene::CScene()
    : m_Select(0)
    , m_SceneList()
    , m_RequestScene()
    , m_BGM()
	, m_Situation(enSituation::Ready)
{
}
//次に呼ぶシーンの取得
std::string CScene::GetRequestScene() const
{
    return m_RequestScene;
}

// シーン遷移更新
void CScene::UpdateTransition(bool UseSelect)
{
    if (m_Situation != enSituation::Trans)
    {
        return;

    }
    //選択肢を使う場合
    if (UseSelect)
    {
        // フェードアウトが完了するまで待つ
        if (!CFade::GetInstance()->FadeOut())
        {
            return;
        }
    }

    // BGM停止
    CSoundManager::Stop(m_BGM);

    // 遷移先の番号
    int index = 0;

    // 選択番号を使う場合
    if (UseSelect)
    {
        index = m_Select;
    }

    // 選択番号の範囲確認
    if (index < 0 ||
        index >= static_cast<int>(m_SceneList.size()))
    {
        return;
    }

    const std::string& nextScene = m_SceneList[m_Select];

    // 遷移先が空ならゲーム終了
    if (nextScene.empty())
    {
        PostQuitMessage(0);
    }
    else
    {
        // 遷移要求を保存
        m_RequestScene = nextScene;
    }
}

void CScene::Selecter(int MaxNo, bool VK)
{
    // 選択不可 or 既に決定済みなら処理しない
    if (MaxNo <= 0 || m_Situation == enSituation::Trans) return;

    // 操作するコントローラーを取得
    int ControlPadNo = GetControlPadNo();
    if (ControlPadNo == -1) return;

    CXInput* pPad = CXInput::GetInstance(ControlPadNo);
    // 入力状態
    bool MovePrev = false;
    bool MoveNext = false;
    // 入力方向切り替え（フラグに応じて操作方向変更）
    if (VK == true)
    {
        // 左右入力（横移動）
        MovePrev = pPad->IsDown(CXInput::KEY::LEFT, true);
        MoveNext = pPad->IsDown(CXInput::KEY::RIGHT, true);
    }
    else
    {
        // 上下入力（縦移動）
        MovePrev = pPad->IsDown(CXInput::KEY::UP, true);
        MoveNext = pPad->IsDown(CXInput::KEY::DOWN, true);
    }

    if (pPad->Update())
    {
        // 左（または上）入力：前の要素へ（ループ）
        if (MovePrev)
        {
            m_Select = (m_Select - 1 + MaxNo) % MaxNo;
        }
        // 右（または下）入力：次の要素へ（ループ）
        if (MoveNext)
        {
            m_Select = (m_Select + 1) % MaxNo;
        }

        // Bボタンで決定
        if (pPad->IsDown(CXInput::KEY::B, true))
        {
            m_Situation = enSituation::Trans;
        }
    }
}

// 接続中のコントローラー番号を取得
int CScene::GetControlPadNo()
{
    static int ControlPadNo = -1;

    // 操作担当が未決定、または切断された場合
    if (ControlPadNo == -1 ||
        !CXInput::GetInstance(ControlPadNo)
        ->IsControllerConnected(ControlPadNo))
    {
        ControlPadNo = -1;

        // 接続中のコントローラーを探す
        for (int i = 0; i < 4; i++)
        {
            CXInput* pad = CXInput::GetInstance(i);
            //コントローラーは接続されているか
            if (pad->IsControllerConnected(i))
            {
                ControlPadNo = i;
                break;
            }
        }
    }

    return ControlPadNo;
}