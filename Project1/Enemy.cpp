/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
	FILE  : Enemy.cpp
	+ ------ Explanation of file --------------------------------------------------------------------------
	敵クラスの実装部
+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */

#include <windows.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "Common.h"

// --- コンストラクタ
Enemy::Enemy() {
	init();
}

// --- デストラクタ
Enemy::~Enemy() {
}

// --- 初期化
void Enemy::init() {
	// 基底クラスの初期化
	CharaBase::init();

	// 敵固有の初期化
	m_useFlg = 0;                    // 最初は非使用
	m_actionNo = eEnemyBlank;
	m_rotation = 0.0f;
	m_speed.x = 0;
	m_speed.y = 4;                   // 落下速度
	m_drawPriority = 1;
}

// --- アクション
int16_t Enemy::action() {
	// 使用されていない場合は何もしない
	if (m_useFlg == 0) {
		return false;
	}

	// --- アクションで分岐
	switch (m_actionNo) {
	case eEnemyBlank:
		m_actionNo = eEnemyFalling;
		break;

	case eEnemyFalling:
	{
		// 落下処理
		m_positionG.y += m_speed.y;

		// 回転処理
		m_rotation += 10.0f;  // 10度ずつ回転
		if (m_rotation >= 360.0f) {
			m_rotation -= 360.0f;
		}

		// 地面との当たり判定
		int groundY = WINDOW_H - GRANDFIXOFFSET - (ENEMY_H / 2);
		if (m_positionG.y >= groundY) {
			m_positionG.y = groundY;

			// 地面で爆発
			SpawnExplosionOnGround((int)m_positionG.x);

			m_actionNo = eEnemyDead;
			m_useFlg = 0;  // 非使用にする
		}

		// プレイヤーとの当たり判定
		int px = (int)g_player.getPositionX();
		int py = (int)g_player.getPositionY();
		int pHalfX = CHARA_SIZE_W / 2;
		int pHalfY = CHARA_SIZE_H / 2;
		int eHalfX = ENEMY_W / 2;
		int eHalfY = ENEMY_H / 2;

		// 無敵時間中でなければ当たり判定
		bool hit = (abs(px - (int)m_positionG.x) < (pHalfX + eHalfX)) &&
			(abs(py - (int)m_positionG.y) < (pHalfY + eHalfY));

		if (hit) {
			// プレイヤーとの間で爆発
			SpawnExplosionBetween(px, py, (int)m_positionG.x, (int)m_positionG.y);

			// 無敵時間中でなければダメージ
			if (g_invincibleCnt == 0) {
				g_playerHp--;
				g_invincibleCnt = 60;  // 約1秒間無敵

				// プレイヤーをノックバック状態にする
				g_player.setActionNo(ePlayerDmg);
				g_player.setSpeedY(DMGJUMP_POWER);  // 上に飛ばす

				// プレイヤーの向きに応じて横方向に飛ばす
				if (g_player.getdirection() == DIRECTION_RIGHT) {
					g_player.setSpeedX(-3);  // 左に飛ばす
				}
				else {
					g_player.setSpeedX(3);   // 右に飛ばす
				}

				// ダメージアニメーション設定
				g_player.m_anim.setAnimData(g_dmgAnim[g_player.getdirection() - 1]);
			}

			// ゲームオーバー判定
			if (g_playerHp <= 0) {
				g_sceneNo = eSceneOver;
			}

			m_actionNo = eEnemyDead;
			m_useFlg = 0;
		}
		break;
	}

	case eEnemyDead:
		m_useFlg = 0;
		break;
	}

	return false;
}