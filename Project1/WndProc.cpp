/*
	WndProc.cpp
	ウィンドウプロシージャ
*/
#include <time.h>
#include <windows.h>
#include <stdio.h>	// --- コンソール用
#include <stdlib.h>
#include <string.h>

#include "Common.h"	// --- 全ファイルでの共通ヘッダー

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	HDC					hDC;			// --- ディスプレイデバイスコンテキスト
	PAINTSTRUCT			ps;			// --- 描画構造体
#include <time.h>
	static HBITMAP		s_hBackBufBmp;	// --- 裏画面生成用ビットマップ
	static BYTE			prev;			// --- 前フレームの状態
	static BYTE			current;		// --- 現フレームの状態
	static int			bX, bY;		// --- 背景の座標
	static float		sX, sY;		// --- スプライトのスケール
	static int			sAlpha;		// --- スプライトの透明度
	static float		sAngle;		// --- スプライトの回転角度
//	TCHAR				s[80] ;			// --- デバッグ用

	int16_t ptrCharaCnt = 0;

	// --- メッセージで分岐
	switch (message)
	{
		/* -------------------------
		|		WM_CREATE
		+ ----------------------- */
	case WM_CREATE:

		srand((unsigned)time(NULL));
		printf("WM_CREATEイベントが発行されました\n");

		// --- ウィンドウハンドルのコピー
		g_hWindow = hWnd;

		// --- 裏画面の作成
		hDC = GetDC(hWnd);							// --- 指定ウィンドウのデバイスコンテキストの取得
		s_hBackBufBmp = CreateCompatibleBitmap(hDC, WINDOW_W, WINDOW_H);	// --- クライアント領域分のビットマップを生成
		g_hBackBuf = CreateCompatibleDC(hDC);		// --- バックバッファ用のデバイスコンテキスト
		g_hWorkBuf = CreateCompatibleDC(hDC);
		g_hWorkDmgBuf = CreateCompatibleDC(hDC);

		SelectObject(g_hBackBuf, s_hBackBufBmp);	// --- バックバッファのDCにBMPをセット
		DeleteObject(s_hBackBufBmp);
		ReleaseDC(hWnd, hDC);	// --- デバイスコンテキストの解放

		// 背景画像の読み込み
		g_bDataBGTable.loadData(TEXT("image/background.bmp"), WINDOW_W, WINDOW_H);

		// --- スプライト用画像を読み込む
		g_bDataSprTable[BMP_ID_PLAYER].loadData(TEXT("image/Player.bmp"), 241, 360);

		//Enemy
		
		g_bDataSprTable[BMP_ID_ENEMY].loadData(TEXT("image/Enemy.bmp"), 32, 128);
		g_bDataSprTable[BMP_ID_FIRE].loadData(TEXT("image/Fire.bmp"), 32, 96);
		g_bDataSprTable[BMP_ID_EXP].loadData(TEXT("image/exp01_all.bmp"), 1200, 75);
		g_bDataSprTable[BMP_ID_DMGFLASH].loadData(TEXT("image/dmgFlash.bmp"), 800, 600);
		g_bDataSprTable[BMP_ID_EFFECT].loadData(TEXT("image/effect.bmp"), 70, 72);



		// 初期動作

		// --- 背景描画
		g_BG.draw();

		// プレイヤーを管理ポインタに格納
		g_ptrCharaArray[ptrCharaCnt] = &g_player;
		ptrCharaCnt++;
		// 敵を管理ポインタに格納
		for (int i = 0; i < MAX_ENEMY; i++) {
			g_ptrCharaArray[ptrCharaCnt] = &g_enemy[i];
			ptrCharaCnt++;
		}

		// --- フレーム単位でタイマーイベントを発生させる
		SetTimer(g_hWindow, 1, GAME_FRAME, NULL);

		break;

		/* -------------------------
		|		WM_TIMER
		+ ----------------------- */
	case WM_TIMER:
		g_key.Update();	// --- キー情報の更新


		// --- 描画物を更新
		SceneLoop();
		DrawLoop();

		// --- 再描画の要求
		InvalidateRect(hWnd, NULL, FALSE);
		break;

		/* -------------------------
		|		WM_PAINT
		+ ----------------------- */
	case WM_PAINT:
		//printf( "WM_PAINTイベントが発行されました\n" );
		hDC = BeginPaint(hWnd, &ps);

		BitBlt(hDC, 0, 0, WINDOW_W, WINDOW_H, g_hBackBuf, 0, 0, SRCCOPY);


		EndPaint(hWnd, &ps);
		break;

		/* -------------------------
		|		WM_DESTROY
		+ ----------------------- */
	case WM_DESTROY:
		printf("WM_DESTROYイベントが発行されました\n");

		// --- タイマーの削除
		KillTimer(hWnd, 1);

		// --- アプリケーション終了を発行
		PostQuitMessage(0);
		break;

		/* -------------------------
		|		default文
		+ ----------------------- */
	default:
		return (DefWindowProc(hWnd, message, wParam, lParam));
	}

	return 0;
}
