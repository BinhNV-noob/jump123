
/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/

	FILE	: TimeProc.cpp
	NAME	: kz-matsu

+ ------ Explanation of file --------------------------------------------------------------------------

	TimerProcクラスの実装部

+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */

#include <windows.h>
#include <stdio.h>

#include "TimeProc.h"

// --- コンストラクタ
TimeProc::TimeProc() {
	timeBeginPeriod(1);
}
// --- デストラクタ
TimeProc::~TimeProc() {
	timeEndPeriod(1);
}
// --- 時間の取得
DWORD TimeProc::getTime() {
	return(timeGetTime());
}
// --- 測定開始
DWORD TimeProc::startTime() {
	m_sTime = timeGetTime();

	return(m_sTime);
}
// --- 測定終了
DWORD TimeProc::endTime() {
	m_eTime = timeGetTime();
	m_pTime = m_eTime - m_sTime;	// --- 経過時間

	return(m_pTime);
}
// --- スリープ
int16_t TimeProc::TheWorld(int16_t arg_theWorldTime) {
	Sleep(arg_theWorldTime);

	return(false);
}
