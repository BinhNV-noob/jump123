
/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/

	FILE	: BitmapData.cpp
	NAME	: kz-matsu

+ ------ Explanation of file --------------------------------------------------------------------------

	BitmapDataクラスの実装部

+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */

#include <iostream>
#include <windows.h>
#include <stdio.h>

#include "BitmapData.h"

// --- コンストラクタ
BitmapData::BitmapData(LPCTSTR arg_pStr, int16_t arg_width, int16_t arg_height)
{
	loadData(arg_pStr, arg_width, arg_height);
}

BitmapData::BitmapData()
{
	m_hBmp = NULL;
	m_width = 0;
	m_height = 0;
}

// --- デストラクタ
BitmapData::~BitmapData()
{
	// --- 使用されていたらオブジェクトの破棄
	clearData();
}

int16_t BitmapData::clearData()
{
	if (m_hBmp != NULL) DeleteObject(m_hBmp);

	return(true);
}

// --- イメージの読み込み
int16_t BitmapData::loadData(LPCTSTR arg_pStr, int16_t arg_width, int16_t arg_height)
{
	// --- 使用されていたらオブジェクトの破棄
	clearData();

	// --- データの読み込みと幅と高さをセット
	m_hBmp = (HBITMAP)LoadImage(NULL, arg_pStr, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
	m_width = arg_width;
	m_height = arg_height;

	printf("%hS was loaded.\n", arg_pStr);
	return(true);
}

// --- ビットマップのハンドルのアクセサ
HBITMAP BitmapData::getBmpData()
{
	return(m_hBmp);
}

// --- ビットマップの幅のアクセサ
int16_t BitmapData::getBmpWidth()
{
	return(m_width);
}

// --- ビットマップの高さのアクセサ
int16_t BitmapData::getBmpHeight()
{
	return(m_height);
}