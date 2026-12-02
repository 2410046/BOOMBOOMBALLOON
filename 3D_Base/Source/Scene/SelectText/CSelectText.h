#pragma once
#include "Asset/CXInput/CXInput.h"

// 押した瞬間だけ true
bool KeyTrigger(int vk);
// 接続中のコントローラー番号を取得
int GetControlPadNo();
//選択肢の設定
void Selecter(
	int& No, int MaxNo, bool& StartFlag, bool VK = false);
