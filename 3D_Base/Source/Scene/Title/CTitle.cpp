#include "CTitle.h"   //タイトルクラス
#include <algorithm>
// 定数定義
namespace
{
	static const D3DXVECTOR3 Back_Pos
		= D3DXVECTOR3(-0.1f, 1.5f, 20.f);	//背景座標
	static const D3DXVECTOR3 Camera_Pos
		= D3DXVECTOR3(0.0f, 1.0f, -2.0f);	//カメラ座標
	static const D3DXVECTOR3 Look_Pos
		= D3DXVECTOR3(0.0f, 1.0f, 10.0f);	//カメラの方向座標
	static const D3DXVECTOR3 Light_Pos
		= D3DXVECTOR3(1.f, 1.f, -1.f);	//ライト座標

	constexpr int SellCount = 2;            //選択肢の数

	constexpr int   LogoCount = 3;          //ロゴの数
	constexpr float LogoSpeed = 0.01f;      //ロゴの速度
	constexpr float LogoScale = 0.8f;       //ロゴのサイズ

	// ロゴの画像サイズ
	constexpr float Width = 804.f;
	constexpr float Height = 200.f;
	//ロゴの表示位置
	const D3DXVECTOR3 Logo_Pos[] =
	{
		{170.f, 100.f, 0.f}, 
		{650.f, 100.f, 0.f},
		{350.f, 250.f, 0.f},
	};

}
//コンストラクタ.
CTitle::CTitle()
	: CScene()
	, m_angle    (-1.59f)
{
		//BGM設定
	m_BGM = L"BGM\\Title";
		// セレクトとゲーム終了
	m_SceneList = { "Select", "" };
}
//デストラクタ
CTitle::~CTitle()
{
	//破棄関数
	Release();
}

//構成関数
void CTitle::Create()
{
	//メッシュのインスタンス作成.
	m_pSky = std::make_unique<CCharacter>();

	for (int i = 0; i < LogoCount; ++i)//ロゴの数
	{
		auto logo = std::make_unique<CUIObject>();
		m_pLogo.push_back(std::move(logo));
	}

	for (int i = 0; i < SellCount; ++i)//選択肢の数
	{
		//選択肢の生成
		auto sel = std::make_unique<CSelectUI>();
		m_pSelect.push_back(std::move(sel));
	}

}

//ロード関数
HRESULT CTitle::LoadData()
{
	for (int i = 0; i < m_pLogo.size(); ++i)//ロゴの数
	{
		//タイトルロゴの読み込み,座標の設定
		m_pLogo[i]->AttachSprite(
			*CAssetManager::GetSprite2D(L"Logo"));
		m_pLogo[i]->SetPosition(Logo_Pos[i]);
		m_pLogo[i]->SetScale(0.f, 0.f, 0.f);
		m_pLogo[i]->SetPatternNo(0,i);
	}

	//選択肢の画像の読み込み、パターン番号の設定、座標の設定
	for (int i = 0; i < m_pSelect.size(); ++i)
	{
		//選択肢の座標
		 const D3DXVECTOR3 Sell_Pos 
			= D3DXVECTOR3(500.f+ i * 40.f, 500.f + i * 100.f, 0.f);	

		m_pSelect[i]->AttachSprite(
			*CAssetManager::GetSprite2D(L"SelectText"));
		m_pSelect[i]->SetPatternNo(i, 0);
		m_pSelect[i]->SetScale(0.f, 0.f, 0.f);
		m_pSelect[i]->SetBasePosition(Sell_Pos);
	}

	//スカイの読み込み、座標の設定
	m_pSky->AttachMesh(
		*CAssetManager::GetStatic(L"Sky\\TitleSky"));

	D3DXQUATERNION quaternion;

	D3DXQuaternionRotationYawPitchRoll(
		&quaternion,
		-D3DX_PI / 1.99f,  // 左90度３．ｆ
		0.0f,
		0.0f);

	m_pSky->SetQuaternion(quaternion);
	// カメラの座標や角度の設定
	CCamera::GetInstance()->SetCamera(Camera_Pos, Look_Pos);
	//ライトの設定
	CCamera::GetInstance()->SetLight(Light_Pos);

	return S_OK;
}

//破棄関数
void CTitle::Release()
{
}

//動作関数
void CTitle::Update()
{
	//BGMをループ再生する
	CSoundManager::PlayLoop(m_BGM);

	switch (m_Situation)
	{
	case CTitle::Ready:
	{  
		static float m_LogoScale = 0.f;//ロゴの拡大率
		// ロゴを動かす
		if (delta_clamp(m_LogoScale += LogoSpeed, LogoScale))
		{
			m_Situation = CTitle::Main;
		}

		// ロゴの拡大率を設定
		for (int i = 0; i < m_pLogo.size(); ++i)
		{
			// 拡大率
			const float Scale = m_LogoScale;
			constexpr float half = 2.f;
			// 拡大時に中心を維持するための座標補正
			D3DXVECTOR3 Pos = Logo_Pos[i];

			Pos.x += Width * (LogoScale - Scale) / half;
			Pos.y += Height * (LogoScale - Scale) / half;

			// 座標と拡大率を設定
			m_pLogo[i]->SetPosition(Pos);
			m_pLogo[i]->SetScale(Scale, Scale, 0.f);
		}
	}
		break;
	case CTitle::Main:
	{
		//選択肢のサイズを上げる
		static float m_SlectScale = 0.f;//選択肢のサイズ
		if (delta_clamp(m_SlectScale += LogoSpeed, 1.f))
		{
			m_Situation = enSituation::Trans;
		}
		//選択肢のサイズを設定
		for (int i = 0; i < m_pSelect.size(); ++i)
		{
			// 拡大率
			const float Scale = m_SlectScale;
			constexpr float half = 2.f;
			// 拡大時に中心を維持するための座標補正
			D3DXVECTOR3 Pos 
				= m_pSelect[i]->GetBasePosition();

			Pos.x += 360.f * (1.f - Scale) / half;
			Pos.y += 64.f * (1.f - Scale) / half;

			// 座標と拡大率を設定
			m_pSelect[i]->SetPosition(Pos);
			m_pSelect[i]->SetScale(Scale, Scale, 0.f);
		}
	}
	//後でマジックナンバーを消して関数制作
		break;
	case CTitle::Trans:	 // 選択中
		//選択肢の設定
		Selecter(m_Select, (int)m_pSelect.size(), m_Start);
		// 選択中のインデックスに応じてスプライトの表示状態（透明度）を更新		
		for (int i = 0; i < m_pSelect.size(); ++i)
		{
			//選択されたときの状態
			m_pSelect[i]->SelectState(i, m_Select, 0);
		}
		Sky();
		// シーン遷移
		UpdateTransition();
		break;
	default:
		break;
	}
}

//描画関数
void CTitle::Draw()
{
	// カメラのインスタンスを取得
	auto* camera = CCamera::GetInstance();

	camera->Camera();		//カメラ関数
	camera->Projection();	//プロジェクション関数

	//背景の描画
	m_pSky->Draw(camera);

	CDirectX11::GetInstance()->SetDepth(false);
	for (size_t i = 0; i < m_pLogo.size(); ++i)
	{
		m_pLogo[i]->Draw();
	}

	//メイン以外は描画しない
	if(m_Situation != CTitle::Ready)
	{
		//選択肢の描画
		for (size_t i = 0; i < m_pSelect.size(); ++i)
		{
			m_pSelect[i]->Draw();
		}
	}

	//フェードの描画
	CFade::GetInstance()->Draw(camera);

	CDirectX11::GetInstance()->SetDepth(true);

}
//スカイの動作
void CTitle::Sky()
{
	//縦に動きながら、横にゆっくり回転
	constexpr float YSpeed = 0.001f;
	constexpr float XSpeed = 0.01f;
	constexpr float MaxAngle = D3DX_PI / 2.0f;
	if (m_angle >= MaxAngle)
	{
		m_angle = 0;
	}
	D3DXQUATERNION Quaternion;
	m_angle -= YSpeed; // 回転速度

	D3DXQuaternionRotationYawPitchRoll(
		&Quaternion,
		m_angle,
		0.f,
		0.0f);
	m_pSky->SetQuaternion(Quaternion);
	float posY = m_pSky->GetPosition().y;
	//プレイヤーを動かす
	m_pSky->UpDown(posY);
}