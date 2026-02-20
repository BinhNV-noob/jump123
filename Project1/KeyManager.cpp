
/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/

	FILE	: KeyManager.cpp
	NAME	: kz-matsu

+ ------ Explanation of file --------------------------------------------------------------------------

	KeyManagerクラスの実装部

+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */

#include <windows.h>
#include <stdio.h>

#include "KeyManager.h"

KeyManager::KeyManager() {
	key_ = 0;
	keyBack_ = 0;
}

// 押されたとき（１度だけ）
bool KeyManager::IsTrigger(KeyCode code)
{
	return ((key_ & (~keyBack_)) & (int)code) != 0;
}

// 押されたとき(そのまま押しっぱなしも込み)
bool KeyManager::IsPress(KeyCode code)
{
	return (key_ & (int)code) != 0;
}

// 離された時
bool KeyManager::IsRelease(KeyCode code)
{
	return (((~key_) & keyBack_) & (int)code) != 0;
}
void KeyManager::Update()
{
	keyBack_ = key_;
	key_ = 0;
	key_ |= GetBits(VK_UP, Up);
	key_ |= GetBits(VK_DOWN, Down);
	key_ |= GetBits(VK_LEFT, Left);
	key_ |= GetBits(VK_RIGHT, Right);
	key_ |= GetBits('R', R);   // Rキーの追加
}
int16_t KeyManager::GetBits(int16_t nVirtKey, KeyCode code)
{
	return GetKeyState(nVirtKey) < 0 ? (int)code : 0;
}
