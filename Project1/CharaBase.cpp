
/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/

	FILE	: CharaBase.cpp
	NAME	: kz-matsu

+ ------ Explanation of file --------------------------------------------------------------------------

	キャラベースクラスの実装部

+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */

#include <windows.h>
#include <stdio.h>
#include <math.h>

#include "Common.h"

CharaBase::CharaBase()
{
	init();
}

CharaBase::~CharaBase()
{

}

void CharaBase::init() {
	m_positionG.x = 0;
	m_positionG.y = 0;
	m_speed.x = 0;
	m_speed.y = 0;
	m_drawPriority = 0;
	m_actionNo = 0;
	m_moveCount = 0;
	m_useFlg = 0;
}

// --- グローバル座標のセット
int16_t CharaBase::setGPoint(int16_t arg_gX, int16_t arg_gY)
{
	m_positionG.x = arg_gX;
	m_positionG.y = arg_gY;

	return(false);
}
