#pragma once
#include <Windows.h>
#include "Asset/CAssetManager/CAssetManager.h"     //アセットマネージャークラス
#include "Asset/CXInput/CXInput.h"	               //コントローラークラス
#include "Camera/CCamera.h"                        //カメラクラス
#include "CGameObject/CUIObject/CUIObject.h"       //UIオブジェクトクラス
#include "CGameObject/CSpriteObject/CFade/CFade.h" //フェードクラス
#include "CGameObject/CUIObject/SelectUI/CSelectUI.h"
#include "DirectX/CDirectX11.h"
#include <memory>
#include <vector>

/********************************************************************************
*	シーンクラス
**/
class CScene 
{
public:
    //コンストラクタ
    CScene();
    //デストラクタ
    virtual ~CScene() = default;

    //構成関数
    virtual void Create()      = 0;
    //ロード関数
    virtual HRESULT LoadData() = 0;
    //破棄関数
    virtual void Release()     = 0;
    //動作関数
    virtual void Update()      = 0;
    //描画関数
    virtual void Draw()        = 0;  

    //次に呼ぶシーンの取得
    std::string GetRequestScene() const;
protected:
    //シーンごとの場面
    enum enSituation
    {
        Ready,
        Main,
        Trans,
    };
    // シーン遷移更新
    void UpdateTransition(bool UseSelect = true);
protected:
    int         m_Select;       //選択No
    bool        m_Start;        //選択決定
    std::wstring m_BGM;         //BGM
    enSituation m_Situation;    //シーンの状態

    std::vector<std::string> m_SceneList;//次に呼ぶシーンリスト
    std::string m_RequestScene;         //次に呼ぶシーン

};

