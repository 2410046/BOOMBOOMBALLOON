#include "CTitle.h"   //タイトルクラス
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
	//const D3DXVECTOR3 Logo_Pos[] =
	//{
	//	{490.f, 200.f, 0.f},
	//	{970.f, 200.f, 0.f},
	//	{650.f, 350.f, 0.f},
	//};
}
//コンストラクタ.
CTitle::CTitle()
	: CScene()
	, m_LogoScale( 0.7f )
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
			= D3DXVECTOR3(470.f+ i * 40.f, 500.f + i * 100.f, 0.f);	

		m_pSelect[i]->AttachSprite(
			*CAssetManager::GetSprite2D(L"SelectText"));
		m_pSelect[i]->SetPatternNo(i, 0);
		m_pSelect[i]->SetScale(0.f, 0.f, 0.f);
		m_pSelect[i]->SetBasePosition(Sell_Pos);
	}

	//スカイの読み込み、座標の設定
	m_pSky->AttachMesh(
		*CAssetManager::GetStatic(L"Sky\\TitleSky"));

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
	case enSituation::Ready:
	{  
		//ロゴの目標サイズ
		constexpr float MaxScale = 0.8f;       

		//拡大速度
		constexpr float ScaleSpeed = 0.003f;
		// ロゴの拡大率を設定
		for (int i = 0; i < m_pLogo.size(); ++i)
		{
			// 拡大時に中心を維持するための座標補正
			D3DXVECTOR3 Pos = Logo_Pos[i];

			if (m_pLogo[i]->CenterScale(
				Pos, m_LogoScale, MaxScale, ScaleSpeed))
			{
				m_Situation = enSituation::Main;
			}
		}
	}
		break;
	case enSituation::Main:
	{
		//選択肢のサイズを上げる
		static float m_SlectScale = 0.f;//選択肢のサイズ
		//選択肢の目標サイズ
		constexpr float MaxScale = 1.f;

		//選択肢のサイズを設定
		for (int i = 0; i < m_pSelect.size(); ++i)
		{
			// 拡大率
			const float Scale = m_SlectScale;
			// 拡大時に中心を維持するための座標補正
			D3DXVECTOR3 Pos 
				= m_pSelect[i]->GetBasePosition();

			if (m_pSelect[i]->CenterScale(Pos, m_SlectScale, MaxScale))
			{
				m_pSelect[i]->SetPosition(Pos);
				m_Situation = enSituation::Select;
			}
		}
	}
		break;
	case enSituation::Select:	 // 選択中
		//選択肢の設定
		Selecter((int)m_pSelect.size());
		// 選択中のインデックスに応じてスプライトの表示状態（透明度）を更新		
		for (int i = 0; i < m_pSelect.size(); ++i)
		{
			//選択されたときの状態
			m_pSelect[i]->SelectState(i, m_Select, 0);
		}
		//スカイを回転させる
		m_pSky->TurnUpdate(-0.001f,true);
		break;
	default:
		break;
	}

	// シーン遷移
	UpdateTransition();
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


	CDirectX11::GetInstance()->SetDepth(true);

	//フェードの描画
	//CFade::GetInstance()->Draw();

}