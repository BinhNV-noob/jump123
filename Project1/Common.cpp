
/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/

	FILE	: Common.cpp
	NAME	: kz-matsu

+ ------ Explanation of file --------------------------------------------------------------------------

	共通での処理、または汎用性がある関数や変数の実体宣言部

+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */

#include <windows.h>
#include <stdio.h>	// --- コンソール用

#include "Common.h"


/* -----------------------------------------------------------------------------------------
|
|       グローバル変数＆オブジェクトの実体宣言
|
+ --------------------------------------------------------------------------------------- */
// --- コンソールウィンドウ
ConsoleWindow g_cWin;

// --- ウィンドウなどのタイトル
TCHAR g_szAppTitle[] = TEXT("1_5_GAME");
TCHAR g_szWndClass[] = TEXT("MasterSample");

// --- インスタンスハンドル
HINSTANCE g_hInstance = NULL;

// --- ウインドウハンドル
HWND g_hWindow = NULL;

// --- バックバッファ
HDC g_hBackBuf = NULL;

// --- 共有のデバイスコンテキスト
HDC g_hWorkBuf = NULL;

// --- 共有のデバイスコンテキスト
HDC g_hWorkDmgBuf = NULL;

// --- キーマネージャー
KeyManager g_key;

// --- タイムプロシージャ
TimeProc g_tProc;


// --- シーン番号
int16_t g_sceneNo = -1;

// ブレット出現カウンタ
int16_t g_bulletRespawncnt = 0;

// --- ビットマップデータ
BitmapData g_bDataSprTable[BMP_DATA_SPR_MAX];	// --- スプライト用
BitmapData g_bDataBGTable;							// --- 背景用

// --- 背景面
BackGround g_BG;

Player	g_player;

// --- スプライト
Sprite g_sprite[OBJ_SPR_MAX];

// アニメーションの処理をする専用のインスタンス
Animation g_anim;

AnimationData g_waitAnim[2][ANIMATION_PATTERN_WAIT + 1];
AnimationData g_walkAnim[2][ANIMATION_PATTERN_WALK + 1];
AnimationData g_jumpAnim[2][ANIMATION_PATTERN_JUMP + 1];
AnimationData g_dmgAnim[2][ANIMATION_PATTERN_DMG + 1];

// --- スプライト一括
CharaBase* g_ptrCharaArray[MAX_PLAYER];

/* -----------------------------------------------------------------------------------------
|
|       グローバル関数の実装部
|
+ --------------------------------------------------------------------------------------- */
