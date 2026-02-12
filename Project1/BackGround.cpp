
/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/

	FILE	: BackGround.cpp
	NAME	: kz-matsu

+ ------ Explanation of file --------------------------------------------------------------------------

	BackGroundクラスの実装部

+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */

#include <windows.h>
#include <stdio.h>

#include "Common.h"

// --- コンストラクタ
BackGround::BackGround()
{
	m_bmpNo = 0;
	m_x = 0;
	m_y = 0;
}

// --- デストラクタ
BackGround::~BackGround()
{
}

// --- 描画したい背景の番号をセット
int16_t BackGround::selectBmp(int16_t arg_bmpNo)
{
	m_bmpNo = arg_bmpNo;

	return(true);
}

// --- 描画したい位置をセット
int16_t BackGround::setPosition(int16_t arg_x, int16_t arg_y)
{
	m_x = arg_x;
	m_y = arg_y;

	return(true);
}

// --- 描画する背景の番号をゲット
int16_t BackGround::getBmpNo()
{
	return(m_bmpNo);
}

// --- 背景描画
int16_t BackGround::draw()
{
	RECT rect;
	rect.top = 0;
	rect.left = 0;
	rect.bottom = WINDOW_H;
	rect.right = WINDOW_W;
	HBRUSH hBr = CreateSolidBrush(RGB(255, 0, 0));

	static HDC     hdcMem = NULL;
	static HBITMAP hbmpMem = NULL;
	static HBITMAP hbmpMemPrev = NULL;

	SelectObject(g_hWorkBuf, g_bDataBGTable.getBmpData());

	BitBlt
	(
		g_hBackBuf,
		m_x,
		m_y,
		g_bDataBGTable.getBmpWidth(),
		g_bDataBGTable.getBmpHeight(),
		g_hWorkBuf,
		0,
		0,
		SRCCOPY
	);

	return(true);
}