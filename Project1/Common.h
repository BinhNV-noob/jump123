
/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/

	FILE	: Common.h
	NAME	: kz-matsu

+ ------ Explanation of file --------------------------------------------------------------------------

	全てのファイルで共通のヘッダーファイル

+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */
#include <vector>	// ベクター型
#include <list>		// リスト型
#include <iostream>


/* -----------------------------------------------------------------------------------------
|
|       DEFINE宣言
|
+ --------------------------------------------------------------------------------------- */

#define GAME_FPS	60						// --- １秒間で６０回の画面更新
#define GAME_FRAME	( 1000 / GAME_FPS )		// --- 1000ミリ秒をFPSで除算で１フレームのスピードを求める

#define BMP_DATA_SPR_MAX	16		// --- スプライト用画像最大数
#define BMP_DATA_BG_MAX		16		// --- 背景用画像最大数
#define BMP_DATA_CBG_MAX	16		// --- チップ背景用画像最大数

#define OBJ_SPR_MAX		128			// --- スプライトオブジェクト最大数
#define OBJ_BG_MAX		4			// --- 背景オブジェクト最大数

#define MAP_X	15					// --- マップ（幅） ループの都合上、できればＸＹが同じ数値のほうがいい
#define MAP_Y	15					// --- マップ（高さ）

#define WINDOW_W 800				// ウインドウサイズ　算出
#define WINDOW_H 600				// ウインドウサイズ　算出

#define ELEVATION 64
//#define WINDOW_W (MAP_X * CHIP_W)	// ウインドウサイズ　算出
//#define WINDOW_H (MAP_Y * CHIP_H)	// ウインドウサイズ　算出

#define ANIME_INTERVAL_P_WAITING 16		// 待ちアニメのインターバル
#define ANIME_INTERVAL_P_WALKING 16		// １歩の時間

#define CHARA_SIZE_W 60					// キャラのサイズ(幅)
#define CHARA_SIZE_H 60					// キャラのサイズ(高さ)

#define ANIMATION_PATTERN_EXPLODE 8		// 爆発コマ数
#define ANIMATION_PATTERN_WAIT 4		// 待ちコマ数
#define ANIMATION_PATTERN_WALK 4		// 歩きコマ数
#define ANIMATION_PATTERN_JUMP 2		// ジャンプコマ数
#define ANIMATION_PATTERN_DMG 1			// ダメージコマ数
#define ANIMATION_PATTERN_JUMPEFFCT 1	// ジャンプエフェクトコマ数

#define GRANDFIXOFFSET 65				// 地面着地オフセット


#define BMP_ID_PLAYER  1				// BMP スプライト画像配列 プレイヤー

#define DIRECTION_RIGHT	1				// 右向き
#define DIRECTION_LEFT	2				// 左向き

// player.bmpの位置割り振り
#define WAIT_RIGHT	1					// 右待ち
#define WAIT_LEFT	2					// 左待ち
#define MOVE_RIGHT	3					// 右移動
#define MOVE_LEFT	4					// 左移動
#define JUMP_RIGHT	5					// 右ジャンプ
#define JUMP_LEFT	6					// 左ジャンプ
#define DMG_RIGHT	5					// 右ジャンプ
#define DMG_LEFT	6					// 左ジャンプ

#define MAX_PLAYER 1					// プレイヤーの最大数

// 固定値 キャラID
#define PLAYER_ID	0						// プレイヤー 0からスタート

//#define JUMPEFFECT_L_ID	MAX_BULLET + 1		// ジャンプエフェクト左
//#define JUMPEFFECT_R_ID	JUMPEFFECT_L_ID + 1 // ジャンプエフェクト右
//#define DMGEFFECT_ID	JUMPEFFECT_R_ID	+ 1 // ダメージエフェクト

// エフェクト配列の固定値
#define EFFECT_ARRAY_JUMP_L 0
#define EFFECT_ARRAY_JUMP_R 1

#define JUMP_POWER	-10					// ジャンプ初速
#define JUMP_GRAVITY 0.5				// ジャンプ重力

#define DMGJUMP_POWER -5				// ダメージ時のジャンプ
#define BULLET_GRAVITY 0.2				// 落下物重力

#define DMGFLASH_NUMBER 10			// ダメージ点滅回数
// --- アニメーションモード
#define ANIM_MODE_STOP 0
#define ANIM_MODE_NEXT 1
#define ANIM_MODE_LOOP 2

// --- アニメーションの状態
#define ANIM_STATE_STOP 0
#define ANIM_STATE_PLAY 1

/* -----------------------------------------------------------------------------------------
|
|       構造体宣言
|
+ --------------------------------------------------------------------------------------- */
// --- アニメーションデータ
struct AnimationData {
	int16_t	bmpNo;			// --- ビットマップ番号
	int16_t	holdTime;		// --- 保持時間
	RECT	cutRect;		// --- 切り取り矩形
	int16_t	animMode;		// --- アニメーションモード
	POINT	hitBox;			// --- そのアニメーション時のヒットボックス

};


// --- doubleのPOINT型
struct PDOUBLE {
	double	x, y;
};

/* -----------------------------------------------------------------------------------------
|
|       共通ヘッダー
|
+ --------------------------------------------------------------------------------------- */
#include "KeyManager.h"		// --- キーマネージャー
#include "SceneLoop.h"		// --- シーン
#include "DrawLoop.h"		// --- 描画
#include "TimeProc.h"		// --- タイムプロシージャ

#include "BackGround.h"		// --- 背景面
#include "BitmapData.h"		// --- ビットマップデータ
#include "ConsoleWindow.h"	// --- コンソールウィンドウ

#include "Object.h"			// --- オブジェクトクラス
#include "Animation.h"		// --- アニメーション
#include "CharaBase.h"		// --- キャラベースクラス
#include "Player.h"			// --- プレイヤー
#include "Sprite.h"			// --- スプライト
#include "Enemy.h"



/* -----------------------------------------------------------------------------------------
|
|       型宣言
|
+ --------------------------------------------------------------------------------------- */
// --- シーンの名前
enum SceneName
{
	eSceneBlank = -1,
	eSceneTitle,
	eScenePlay,
	eSceneClear,
	eSceneOver,
};

/* -----------------------------------------------------------------------------------------
|
|       プロトタイプ宣言
|
+ --------------------------------------------------------------------------------------- */

void SpawnExplosion(int cx, int cy);
void SpawnExplosionOnGround(int enemyCx);
void SpawnExplosionBetween(int ax, int ay, int bx, int by);
/* -----------------------------------------------------------------------------------------
|
|       外部参照宣言
|
+ --------------------------------------------------------------------------------------- */
// --- コンソールウィンドウ
extern ConsoleWindow g_cWin;

// --- ウィンドウなどのタイトル
extern TCHAR g_szAppTitle[];
extern TCHAR g_szWndClass[];

// --- インスタンスハンドル
extern HINSTANCE g_hInstance;

// --- ウインドウハンドル
extern HWND g_hWindow;

// --- バックバッファ
extern HDC g_hBackBuf;

// --- 共有のデバイスコンテキスト
extern HDC g_hWorkBuf;

// --- 共有のデバイスコンテキスト
extern HDC g_hWorkDmgBuf;

// --- キーマネージャー
extern KeyManager g_key;

// --- タイムプロシージャ ---
extern TimeProc g_tProc;

// --- シーン番号
extern int16_t g_sceneNo;

extern int16_t g_bulletRespawncnt;

// --- スプライト
extern Sprite g_sprite[];

// --- ビットマップデータ
extern BitmapData g_bDataSprTable[];
extern BitmapData g_bDataBGTable;

// --- 背景面
extern BackGround g_BG;

// --- プレイヤー
extern Player g_player;

// アニメーションの処理をする専用のインスタンス
extern Animation g_anim;


extern AnimationData g_waitAnim[][ANIMATION_PATTERN_WAIT + 1];	// --- プレイヤー待ちアニメーションデータ
extern AnimationData g_walkAnim[][ANIMATION_PATTERN_WALK + 1];	// --- プレイヤー歩きアニメーションデータ
extern AnimationData g_jumpAnim[][ANIMATION_PATTERN_JUMP + 1];	// --- プレイヤージャンプアニメーションデータ
extern AnimationData g_dmgAnim[][ANIMATION_PATTERN_DMG + 1];	// --- プレイヤーダメージアニメーションデータ

extern AnimationData g_explodeAnim[];




// ENEMY

#define BMP_ID_ENEMY 2
#define BMP_ID_FIRE 3
#define BMP_ID_EXP 4
#define	BMP_ID_DMGFLASH 5
#define	BMP_ID_EFFECT 6
#define MAX_ENEMY 8

#define ENEMY_W 32
#define ENEMY_H 32
#define FIRE_W  32
#define FIRE_H  32


// --- キャラベースポインタ
//extern CharaBase* g_ptrCharaArray[MAX_PLAYER];
#define MAX_CHARA (MAX_PLAYER + MAX_ENEMY)  // Tổng số character
extern CharaBase* g_ptrCharaArray[MAX_CHARA];

//struct EnemyFalling {
//	int x, y;
//	int vy;
//	int active;
//	float deg;
//
//};
//extern EnemyFalling g_enemy[MAX_ENEMY];
//extern int g_enemySpawnCnt;
extern Enemy g_enemy[MAX_ENEMY];
extern int g_enemySpawnCnt;

//dame / flash

extern int g_playerHp;
extern int g_invincibleCnt;

//no

#define BMP_ID_EXP 4
#define EXP_W 150
#define EXP_H 75
#define MAX_EXP 16
#define EXP_FRAME_MAX 16

struct Explosion {
	int x, y;
	int frame;      // 0..15
	int active;
	int tick;
	int wait;
};
extern Explosion g_exp[MAX_EXP];


