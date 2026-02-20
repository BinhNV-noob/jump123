/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
	FILE  : SceneLoop.cpp
+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */

#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "Common.h"

#define EXP_FRAME_MAX 16
#define EXP_ANIM_INTERVAL 2

int16_t SceneLoop() {
	switch (g_sceneNo) {
	case eSceneBlank:
		g_sceneNo = eSceneTitle;
		break;

	case eSceneTitle:
	{
		g_player.setGPoint(100, WINDOW_H - GRANDFIXOFFSET - (CHARA_SIZE_H / 2));
		g_playerHp = 3;
		g_invincibleCnt = 0;
		g_enemySpawnCnt = 0;

		for (int i = 0; i < MAX_ENEMY; i++) {
			g_enemy[i].init();
			g_enemy[i].setUseFlg(0);
		}

		for (int i = 0; i < MAX_EXP; i++) {
			g_exp[i].active = 0;
		}

		g_sceneNo = eScenePlay;
		break;
	}

	case eScenePlay:
	{
		// =====================
		// Soft Reset
		// =====================
		if (g_key.IsTrigger(KeyManager::R)) {
			g_sceneNo = eSceneTitle;
			break;
		}

		// =====================
		// Player update
		// =====================
		for (int16_t i = 0; i < MAX_PLAYER; i++) {
			if (g_ptrCharaArray[i] && g_ptrCharaArray[i]->getUseFlg()) {
				g_ptrCharaArray[i]->action();
			}
		}

		// =====================
		// Spawn enemy
		// =====================
		g_enemySpawnCnt++;
		if (g_enemySpawnCnt >= 60) {
			g_enemySpawnCnt = 0;

			for (int i = 0; i < MAX_ENEMY; i++) {
				if (g_enemy[i].getUseFlg() == 0) {
					g_enemy[i].setUseFlg(1);
					g_enemy[i].setActionNo(eEnemyBlank);

					int startX = (ENEMY_W / 2) + (rand() % (WINDOW_W - ENEMY_W));
					int startY = -(ENEMY_H / 2);

					g_enemy[i].setPositionX(startX);
					g_enemy[i].setPositionY(startY);
					g_enemy[i].setSpeedY(4);
					g_enemy[i].setRotation(0.0f);

					break;
				}
			}
		}

		// =====================
		// Enemy update
		// =====================
		for (int i = 0; i < MAX_ENEMY; i++) {
			if (g_enemy[i].getUseFlg()) {
				g_enemy[i].action();
			}
		}

		// =====================
		// Invincible countdown
		// =====================
		if (g_invincibleCnt > 0) {
			g_invincibleCnt--;
		}

		// =====================
		// Update explosion
		// =====================
		for (int i = 0; i < MAX_EXP; i++) {
			if (!g_exp[i].active) continue;

			g_exp[i].tick++;
			if (g_exp[i].tick >= EXP_ANIM_INTERVAL) {
				g_exp[i].tick = 0;
				g_exp[i].frame++;

				if (g_exp[i].frame >= EXP_FRAME_MAX) {
					g_exp[i].active = 0;
				}
			}
		}

		for (int i = 1; i < OBJ_SPR_MAX; i++) {
			g_sprite[i].clearSprite();
		}

		// =====================
		// Draw sprites
		// =====================
		int sprIdx = 1; 

		// ---- Enemy (with rotation)
		for (int i = 0; i < MAX_ENEMY && sprIdx < OBJ_SPR_MAX; i++) {
			if (!g_enemy[i].getUseFlg()) continue;

			g_sprite[sprIdx].setSprite(
				BMP_ID_ENEMY,
				(int)g_enemy[i].getPositionX() - (ENEMY_W / 2),
				(int)g_enemy[i].getPositionY() - (ENEMY_H / 2),
				0, 0,
				ENEMY_W, ENEMY_H
			);

			g_sprite[sprIdx].setRotateFlg(true);
			g_sprite[sprIdx].setRotate(g_enemy[i].getRotation());

			sprIdx++;
		}

		for (int i = 0; i < MAX_EXP && sprIdx < OBJ_SPR_MAX; i++) {
			if (!g_exp[i].active) continue;

			int u = g_exp[i].frame * EXP_W;  
			int v = 0;

			g_sprite[sprIdx].setSprite(
				BMP_ID_EXP,
				g_exp[i].x - (EXP_W / 2),      
				g_exp[i].y - (EXP_H / 2),      
				u, v,                          
				EXP_W, EXP_H                   
			);

			
			g_sprite[sprIdx].setRotateFlg(false);
			g_sprite[sprIdx].setAlphaFlg(false);
			g_sprite[sprIdx].setScaleFlg(false);

			sprIdx++;
		}

		
		if (g_invincibleCnt > 0 && (g_invincibleCnt % 8 < 4)) {
			if (sprIdx < OBJ_SPR_MAX) {
				g_sprite[sprIdx].setSprite(
					BMP_ID_DMGFLASH,
					0, 0,
					0, 0,
					WINDOW_W, WINDOW_H
				);
				g_sprite[sprIdx].setAlphaFlg(true);
				g_sprite[sprIdx].setAlpha(100);
				g_sprite[sprIdx].setRotateFlg(false);
				g_sprite[sprIdx].setScaleFlg(false);
				sprIdx++;
			}
		}

		break;
	}

	case eSceneOver:
		if (g_key.IsTrigger(KeyManager::R)) {
			g_sceneNo = eSceneTitle;
		}
		break;
	}

	return false;
}