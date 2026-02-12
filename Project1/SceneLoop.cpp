
/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/

	FILE	: SceneLoop.cpp
	NAME	: kz-matsu

+ ------ Explanation of file --------------------------------------------------------------------------

	シーンの遷移を行う

+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */

#include <windows.h>
#include <stdio.h>

#include "Common.h"

// シーンの遷移を行う
int16_t SceneLoop()
{
	int16_t enemy_cnt = 0;
	// --- シーンの名前によって分岐
	switch (g_sceneNo)
	{
		// --- ブランク
	case eSceneBlank:
		g_sceneNo++;
		break;

		// --- タイトル
	case eSceneTitle:
		// プレイヤー初期値セット
		g_player.setGPoint(100, WINDOW_H - ELEVATION - (CHARA_SIZE_H / 2));
		g_sceneNo++;
		break;

		// --- プレイ中
	case eScenePlay:
		// プレイヤーの動作
		for (int16_t i = 0; i < MAX_PLAYER; i++) {
			if (g_ptrCharaArray[i] != NULL) {
				if (g_ptrCharaArray[i]->getUseFlg()) {
					g_ptrCharaArray[i]->action();
				}
			}
		}
		break;

		// --- ゲームクリア
	case eSceneClear:
		g_sceneNo = eSceneBlank;
		break;

		// --- ゲームオーバー
	case eSceneOver:
		g_sceneNo = eSceneTitle;
		break;
	}

	return(false);
}
