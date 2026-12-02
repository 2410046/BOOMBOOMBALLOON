#pragma once
#include "CGameObject/CMeshObject/CPlayer/CPlayer.h"

class CCom : public CPlayer
{
public:
    CCom();
    virtual ~CCom() override = default;

protected:

    // COMの行動状態
    enum class enCOMState
    {
        Chase,      // 接近
        KeepDist,   // 距離を保つ
        Attack,     // 攻撃
        Avoid       // 回避
    };

    // 人間操作の代わりにAI思考による操作を実行
    virtual void Controller()override;

private:
    // 一番近いターゲット（他のプレイヤー）を取得
    CPlayer* GetNearestTarget();

    // COMの思考ロジック
    void UpdateAI();

private:
    enCOMState m_ComState;
    int m_ThinkTimer; // 行動切り替え用のタイマー
};