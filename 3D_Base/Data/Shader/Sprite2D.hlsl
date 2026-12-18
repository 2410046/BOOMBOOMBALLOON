/*********************************************************************
*	スプライト2Dクラス用シェーダファイル.
**/
//グローバル変数.
//テクスチャは レジスタ t(n).
Texture2D		g_Texture	: register( t0 );
//サンプラは レジスタ s(n).
SamplerState	g_samLinear	: register( s0 );

//コンスタントバッファ.
//アプリ側と同じバッファサイズになっている必要がある.
cbuffer per_mesh : register( b0 )	//レジスタ番号.
{
	matrix	g_mWorld	: packoffset(c0);	//ワールド行列.
	float4	g_Color		: packoffset(c4);	//色（RGBA:xyzw）.
	float4	g_UV		: packoffset(c5);	//UV座標（xyしか使わない）.
	float	g_ViewPortW	: packoffset(c6);	//ビューポート幅
	float	g_ViewPortH	: packoffset(c7);	//ビューポート高さ
    float   g_IrisScale : packoffset(c8);	//縮小率
};

//頂点シェーダの出力パラメータ.
//頂点シェーダで制御した複数の値をピクセルシェーダ側に渡すために用意している.
struct VS_OUTPUT
{
	float4	Pos		: SV_Position;	//座標（SV_:System-Value Semantics）.
	float2	UV		: TEXCOORD0;	//UV座標.
};

//頂点シェーダ.
//主にモデルの頂点の表示位置を決定する.
VS_OUTPUT VS_Main(
	float4 Pos	: POSITION,
	float2 UV	: TEXCOORD )
{
	VS_OUTPUT output = (VS_OUTPUT)0;
	output.Pos = mul( Pos, g_mWorld );
	
	//スクリーン座標に合わせる計算
    output.Pos.x = (output.Pos.x / g_ViewPortW) * 2.f - 1.f;
    output.Pos.y = 1.f - (output.Pos.y / g_ViewPortH) * 2.f;
	
	// UV座標
    float2 localUV = UV;

  //  // アイリスアウト中だけUVを操作
  //  if (g_IrisScale < 1.0f)
  //  {
  //     // // UVの中心を基準に縮小
  //     // localUV = (UV - 0.5f) / max(g_IrisScale, 0.001f) + 0.5f;

  //     //// UVが画像の範囲外に出ないようにする
  //     // localUV = saturate(localUV);
		

  //  // 中心を基準にUVを縮小
  //      localUV = (UV - float2(0.5f, 0.5f))
  //            / max(g_IrisScale, 0.001f)
  //            + float2(0.5f, 0.5f);
		
		//localUV = saturate(localUV);

  //  }

// UV座標を設定
    output.UV = localUV;
	
	//UVスクロール(UV座標を操作する)
    output.UV.x += g_UV.x;
    output.UV.y += g_UV.y;

	return output;
}

//ピクセルシェーダ.
//画面上に評されるピクセル（ドット1つ分）の色を決定する.
float4 PS_Main( VS_OUTPUT input ) : SV_Target
{
  // 完全に閉じたら黒画面
    if (g_IrisScale <= 0.001f)
    {
        return float4(0.f, 0.f, 0.f, 1.f);
    }

    // 中心からの距離を拡大してサンプリングする
    float2 localUV =
        (input.UV - float2(0.5f, 0.5f))
        / g_IrisScale
        + float2(0.5f, 0.5f);

    // 画像の範囲外は黒にする
    if (localUV.x < 0.f || localUV.x > 1.f ||
        localUV.y < 0.f || localUV.y > 1.f)
    {
        return float4(0.f, 0.f, 0.f, 1.f);
    }

    // ウサギ穴の画像を取得
    float4 color = g_Texture.Sample(g_samLinear, localUV);


	//プログラム制御のα値をテクスチャが持っているα値にかけ合わせる.
	color.a *= g_Color.a;

	return color;
}