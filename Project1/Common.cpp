/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
	FILE  : Common.cpp
	
+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */

#include <windows.h>
#include <stdio.h>
#include "Common.h"

/* -----------------------------------------------------------------------------------------
|       グローバル変数＆オブジェクトの実体宣言
+ --------------------------------------------------------------------------------------- */
ConsoleWindow g_cWin;
TCHAR g_szAppTitle[] = TEXT("1_5_GAME");
TCHAR g_szWndClass[] = TEXT("MasterSample");
HINSTANCE g_hInstance = NULL;
HWND g_hWindow = NULL;
HDC g_hBackBuf = NULL;
HDC g_hWorkBuf = NULL;
HDC g_hWorkDmgBuf = NULL;
KeyManager g_key;
TimeProc g_tProc;
int16_t g_sceneNo = -1;
int16_t g_bulletRespawncnt = 0;
BitmapData g_bDataSprTable[BMP_DATA_SPR_MAX];
BitmapData g_bDataBGTable;
BackGround g_BG;
Player g_player;
Sprite g_sprite[OBJ_SPR_MAX];
Animation g_anim;
AnimationData g_waitAnim[2][ANIMATION_PATTERN_WAIT + 1];
AnimationData g_walkAnim[2][ANIMATION_PATTERN_WALK + 1];
AnimationData g_jumpAnim[2][ANIMATION_PATTERN_JUMP + 1];
AnimationData g_dmgAnim[2][ANIMATION_PATTERN_DMG + 1];
CharaBase* g_ptrCharaArray[MAX_CHARA];
Enemy g_enemy[MAX_ENEMY];
int g_enemySpawnCnt = 0;
int g_playerHp = 3;
int g_invincibleCnt = 0;
Explosion g_exp[MAX_EXP] = {};




void SpawnExplosion(int cx, int cy) {
	for (int i = 0; i < MAX_EXP; i++) {
		if (!g_exp[i].active) {
			g_exp[i].active = 1;
			g_exp[i].x = cx;
			g_exp[i].y = cy;
			g_exp[i].frame = 0;
			g_exp[i].tick = 0;
			return;
		}
	}
}

void SpawnExplosionOnGround(int enemyCx) {

	int groundY = WINDOW_H - GRANDFIXOFFSET;

	int expCy = groundY - (EXP_H / 2);

	SpawnExplosion(enemyCx, expCy);
}


void SpawnExplosionBetween(int ax, int ay, int bx, int by) {
	SpawnExplosion((ax + bx) / 2, (ay + by) / 2);
}