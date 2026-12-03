#pragma once
#include "CGameObject/CUIObject/CUIObject.h"
/********************************************************************************
*	ナンバークラス
*   数字を描画やアニメーションを管理する基底クラス
**/
class Number
    :public CUIObject
{
public:
    //コンストラクタ
    Number();
	virtual ~Number() = default;
protected:
    //--------------------------------------
    // 数字を描画
    // value      : 表示する数値
    // Space      : 数字同士の間隔
    // digitCount : 表示する桁数
    //--------------------------------------
    void NumberDraw(
        int value, float Space, int digitCount = 4);
    //--------------------------------------
    //数字のカウントアニメーション
    // TargetScore      : 目標数値
    // DisplayScore     : 表示数値
    //--------------------------------------
    void CountUp(int Targetvalue, int& Displayvalue);
protected:
    int			m_Patten;		  //画像の位置
    int		    m_NumberCount;    //加算アニメーション
	float       m_Scale;		  //サイズ
    int         m_RankCount;      //数字のカウント

};
