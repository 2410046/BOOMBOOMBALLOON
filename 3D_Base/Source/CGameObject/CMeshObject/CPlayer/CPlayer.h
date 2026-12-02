#pragma once
#include "CMeshObject/CCharacter.h"
#include "CCount/CCount.h"
#include "Reaction/CReactionApply/CReactionFactory.h"
#include "Asset/CXInput/CXInput.h"

/********************************************************************************
* プレイヤークラス
**/
class CPlayer
	: public CCharacter,public CollisionListener,public CCount
	//キャラクタークラスを継承.
{
public:
	// プレイヤーの状態
	enum enMoveState
	{
		App = 0,		// 出現
		Live,			// 生存状態
		Boost,			// ブースト状態
		Shot,			// 射撃状態
		Down,			// ダウン状態
		Turn,			// 回転状態
		Dead,	        // 死亡状態
		None,
	};

public:
	//コンストラクタ
	CPlayer();
	//デストラクタ
	virtual ~CPlayer() override;
	//動作関数
	virtual void Update() override;
	//描画関数
	virtual void Draw(
		const CCamera* pCamera ) override;
	//プレイヤーの出現
	bool Spawn();
	//プレイヤーのサイズを変更
	void Delta_State();
public:
	//状態を取得
	bool GetShot() const{ return m_MoveState == enMoveState::Shot;}
	//ポイントを取得
	int  GetPoint();
	//ライフを取得
	int  GetLife() { return m_Life; }
	// 他のプレイヤーリストを設定・参照するための関数を追加
	void SetTargetPlayers(const std::vector<CPlayer*>& players) { m_pOtherPlayers = players; }
protected:
	//当たり判定
	void OnCollision(
		CollisionBase* pCollider) override;
	//コントローラー操作
	virtual void Controller();
	//移動制限
	void UpdateMoveLimit();
protected:  
	int         m_Life;			//ライフの数
	int			m_Point;		//スコアに追加するポイント
	float       Base_Size;		//プレイヤーのサイズ
	enMoveState	m_MoveState;	//移動状態

	std::unordered_map<std::string, ::EsHandle> m_Effect;

	std::shared_ptr<CReaction>	m_pReaction;	//リアクション
	std::vector<CPlayer*> m_pOtherPlayers; // 参照用他プレイヤーリスト
};