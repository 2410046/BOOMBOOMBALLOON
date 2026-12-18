#include "SceneManager.h"

#include "Scene/Title/CTitle.h"     //タイトルクラス
#include "Scene/CSelect/CSelect.h"  //セレクトクラス
#include "Scene/CGame/CGame.h"      //ゲームクラス
#include "Scene/CResult/CResult.h"  //リザルトクラス
SceneManager::SceneManager()
    : m_pScene(nullptr)
    , m_hWnd()
    , m_IrisInStart( true )
{
}
SceneManager::~SceneManager()
{
    //解放
    Release();
}
// 最初のシーンを構築
HRESULT SceneManager::NewScene(HWND hWnd)
{
    m_hWnd = hWnd;
    //最初はタイトルシーン
    NextScene("Title");
    return S_OK;
}


// 現在のシーンを更新
void SceneManager::Update()
{
    if (m_pScene != nullptr)
    {
        //// アイリスイン
        if (m_IrisInStart)
        {
            if (!CFade::GetInstance()->IrisIn())
            {
                return;
            }

            m_IrisInStart = false;
        }

        m_pScene->Update();

        // 遷移要求があればシーンを切り替える
        if (!m_pScene->GetRequestScene().empty())
        {
            std::string nextScene = m_pScene->GetRequestScene();

            // 次のシーン
            NextScene(nextScene);

            // 次のシーンでアイリスインを開始
            m_IrisInStart = true;
        }
    
    }
}
// 現在のシーンを描画
void SceneManager::Draw()
{
    if (m_pScene != nullptr)
    {
        m_pScene->Draw();
    }
}

// 現在のシーンを解放
void SceneManager::Release()
{
    if (m_pScene != nullptr)
    {
        m_pScene.reset();
    }
}

// 現在のシーンを更新
void SceneManager::NextScene(std::string scene)
{
    Release();

    SceneList(scene);

    if (m_pScene)
    {
        m_pScene->Create();
        m_pScene->LoadData();
    }
}
//シーンの種類
void SceneManager::SceneList(std::string scene)
{
    //シーン作成
    if (scene == "Title")
    {
        //タイトル
        m_pScene = std::make_unique<CTitle>();
    }
    else if (scene == "Select")
    {
        //セレクト
        m_pScene = std::make_unique<CSelect>();
    }
    else if (scene == "Game")
    {
        //ゲーム
        m_pScene = std::make_unique<CGame>();
    }
    else if (scene == "Result")
    {
        //リザルト
        m_pScene = std::make_unique<CResult>();
    }
}