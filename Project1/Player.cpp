
/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/

	FILE	: Player.cpp
	NAME	: kz-matsu

+ ------ Explanation of file --------------------------------------------------------------------------

	プレイヤークラスの実装部

+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */

#include <windows.h>
#include <stdio.h>
#include <math.h>

#include "Common.h"

Player::Player()
{
	init();
}

Player::~Player()
{
}

void Player::init() {


	// --- プレイヤーアニメーションデータのセット
	for (int16_t i = 0; i <= ANIMATION_PATTERN_WAIT; i++) {
		// 待ち
		g_waitAnim[DIRECTION_RIGHT - 1][i].bmpNo = BMP_ID_PLAYER;
		g_waitAnim[DIRECTION_RIGHT - 1][i].holdTime = ANIME_INTERVAL_P_WAITING / ANIMATION_PATTERN_WAIT;
		g_waitAnim[DIRECTION_RIGHT - 1][i].cutRect.left = i * CHARA_SIZE_W;
		g_waitAnim[DIRECTION_RIGHT - 1][i].cutRect.top = (WAIT_RIGHT - 1) * CHARA_SIZE_H; ;
		g_waitAnim[DIRECTION_RIGHT - 1][i].cutRect.right = CHARA_SIZE_W;
		g_waitAnim[DIRECTION_RIGHT - 1][i].cutRect.bottom = CHARA_SIZE_H;
		g_waitAnim[DIRECTION_RIGHT - 1][i].animMode = ANIM_MODE_NEXT;

		g_waitAnim[DIRECTION_LEFT - 1][i].bmpNo = BMP_ID_PLAYER;
		g_waitAnim[DIRECTION_LEFT - 1][i].holdTime = ANIME_INTERVAL_P_WAITING / ANIMATION_PATTERN_WAIT;
		g_waitAnim[DIRECTION_LEFT - 1][i].cutRect.left = i * CHARA_SIZE_W;
		g_waitAnim[DIRECTION_LEFT - 1][i].cutRect.top = (WAIT_LEFT - 1) * CHARA_SIZE_H;
		g_waitAnim[DIRECTION_LEFT - 1][i].cutRect.right = CHARA_SIZE_W;
		g_waitAnim[DIRECTION_LEFT - 1][i].cutRect.bottom = CHARA_SIZE_H;
		g_waitAnim[DIRECTION_LEFT - 1][i].animMode = ANIM_MODE_NEXT;

		switch (i) {
		case 3:
			g_waitAnim[DIRECTION_RIGHT - 1][i].animMode = ANIM_MODE_LOOP;
			g_waitAnim[DIRECTION_LEFT - 1][i].animMode = ANIM_MODE_LOOP;
			break;

		case 4:
			g_waitAnim[DIRECTION_RIGHT - 1][i].cutRect.left = 0;
			g_waitAnim[DIRECTION_RIGHT - 1][i].holdTime = 0;
			g_waitAnim[DIRECTION_RIGHT - 1][i].animMode = ANIM_MODE_STOP;
			g_waitAnim[DIRECTION_LEFT - 1][i].cutRect.left = 0;
			g_waitAnim[DIRECTION_LEFT - 1][i].holdTime = 0;
			g_waitAnim[DIRECTION_LEFT - 1][i].animMode = ANIM_MODE_STOP;
			break;
		}
	}

	for (int16_t i = 0; i <= ANIMATION_PATTERN_WALK; i++) {
		// 歩き
		g_walkAnim[DIRECTION_RIGHT - 1][i].bmpNo = BMP_ID_PLAYER;
		g_walkAnim[DIRECTION_RIGHT - 1][i].holdTime = ANIME_INTERVAL_P_WALKING / ANIMATION_PATTERN_WALK;
		g_walkAnim[DIRECTION_RIGHT - 1][i].cutRect.left = i * CHARA_SIZE_W;
		g_walkAnim[DIRECTION_RIGHT - 1][i].cutRect.top = (MOVE_RIGHT - 1) * CHARA_SIZE_H; ;
		g_walkAnim[DIRECTION_RIGHT - 1][i].cutRect.right = CHARA_SIZE_W;
		g_walkAnim[DIRECTION_RIGHT - 1][i].cutRect.bottom = CHARA_SIZE_H;
		g_walkAnim[DIRECTION_RIGHT - 1][i].animMode = ANIM_MODE_NEXT;

		g_walkAnim[DIRECTION_LEFT - 1][i].bmpNo = BMP_ID_PLAYER;
		g_walkAnim[DIRECTION_LEFT - 1][i].holdTime = ANIME_INTERVAL_P_WALKING / ANIMATION_PATTERN_WALK;
		g_walkAnim[DIRECTION_LEFT - 1][i].cutRect.left = i * CHARA_SIZE_W;
		g_walkAnim[DIRECTION_LEFT - 1][i].cutRect.top = (MOVE_LEFT - 1) * CHARA_SIZE_H;
		g_walkAnim[DIRECTION_LEFT - 1][i].cutRect.right = CHARA_SIZE_W;
		g_walkAnim[DIRECTION_LEFT - 1][i].cutRect.bottom = CHARA_SIZE_H;
		g_walkAnim[DIRECTION_LEFT - 1][i].animMode = ANIM_MODE_NEXT;
		switch (i) {
		case 3:
			g_walkAnim[DIRECTION_RIGHT - 1][i].animMode = ANIM_MODE_LOOP;
			g_walkAnim[DIRECTION_LEFT - 1][i].animMode = ANIM_MODE_LOOP;
			break;

		case 4:
			g_walkAnim[DIRECTION_RIGHT - 1][i].cutRect.left = 0;
			g_walkAnim[DIRECTION_RIGHT - 1][i].holdTime = 0;
			g_walkAnim[DIRECTION_RIGHT - 1][i].animMode = ANIM_MODE_STOP;

			g_walkAnim[DIRECTION_LEFT - 1][i].cutRect.left = 0;
			g_walkAnim[DIRECTION_LEFT - 1][i].holdTime = 0;
			g_walkAnim[DIRECTION_LEFT - 1][i].animMode = ANIM_MODE_STOP;
			break;
		}
	}

	for (int16_t i = 0; i <= ANIMATION_PATTERN_JUMP; i++) {
		// ジャンプ
		g_jumpAnim[DIRECTION_RIGHT - 1][i].bmpNo = BMP_ID_PLAYER;
		g_jumpAnim[DIRECTION_RIGHT - 1][i].holdTime = 1000;
		g_jumpAnim[DIRECTION_RIGHT - 1][i].cutRect.left = i * CHARA_SIZE_W;
		g_jumpAnim[DIRECTION_RIGHT - 1][i].cutRect.top = (JUMP_RIGHT - 1) * CHARA_SIZE_H;
		g_jumpAnim[DIRECTION_RIGHT - 1][i].cutRect.right = CHARA_SIZE_W;
		g_jumpAnim[DIRECTION_RIGHT - 1][i].cutRect.bottom = CHARA_SIZE_H;
		g_jumpAnim[DIRECTION_RIGHT - 1][i].animMode = ANIM_MODE_LOOP;

		g_jumpAnim[DIRECTION_LEFT - 1][i].bmpNo = BMP_ID_PLAYER;
		g_jumpAnim[DIRECTION_LEFT - 1][i].holdTime = 1000;
		g_jumpAnim[DIRECTION_LEFT - 1][i].cutRect.left = i * CHARA_SIZE_W;
		g_jumpAnim[DIRECTION_LEFT - 1][i].cutRect.top = (JUMP_LEFT - 1) * CHARA_SIZE_H;
		g_jumpAnim[DIRECTION_LEFT - 1][i].cutRect.right = CHARA_SIZE_W;
		g_jumpAnim[DIRECTION_LEFT - 1][i].cutRect.bottom = CHARA_SIZE_H;
		g_jumpAnim[DIRECTION_LEFT - 1][i].animMode = ANIM_MODE_LOOP;

		if (i == 2) {
			g_jumpAnim[DIRECTION_RIGHT - 1][i].cutRect.left = 0;
			g_jumpAnim[DIRECTION_RIGHT - 1][i].holdTime = 0;
			g_jumpAnim[DIRECTION_RIGHT - 1][i].animMode = ANIM_MODE_STOP;

			g_jumpAnim[DIRECTION_LEFT - 1][i].cutRect.left = 0;
			g_jumpAnim[DIRECTION_LEFT - 1][i].holdTime = 0;
			g_jumpAnim[DIRECTION_LEFT - 1][i].animMode = ANIM_MODE_STOP;
		}
	}

	for (int16_t i = 0; i <= ANIMATION_PATTERN_DMG; i++) {
		// ダメージ
		g_dmgAnim[DIRECTION_RIGHT - 1][i].bmpNo = BMP_ID_PLAYER;
		g_dmgAnim[DIRECTION_RIGHT - 1][i].holdTime = 0;
		g_dmgAnim[DIRECTION_RIGHT - 1][i].cutRect.left = 120;
		g_dmgAnim[DIRECTION_RIGHT - 1][i].cutRect.top = (DMG_RIGHT - 1) * CHARA_SIZE_H;
		g_dmgAnim[DIRECTION_RIGHT - 1][i].cutRect.right = CHARA_SIZE_W;
		g_dmgAnim[DIRECTION_RIGHT - 1][i].cutRect.bottom = CHARA_SIZE_H;
		g_dmgAnim[DIRECTION_RIGHT - 1][i].animMode = ANIM_MODE_STOP;

		g_dmgAnim[DIRECTION_LEFT - 1][i].bmpNo = BMP_ID_PLAYER;
		g_dmgAnim[DIRECTION_LEFT - 1][i].holdTime = 0;
		g_dmgAnim[DIRECTION_LEFT - 1][i].cutRect.left = 120;
		g_dmgAnim[DIRECTION_LEFT - 1][i].cutRect.top = (DMG_LEFT - 1) * CHARA_SIZE_H;
		g_dmgAnim[DIRECTION_LEFT - 1][i].cutRect.right = CHARA_SIZE_W;
		g_dmgAnim[DIRECTION_LEFT - 1][i].cutRect.bottom = CHARA_SIZE_H;
		g_dmgAnim[DIRECTION_LEFT - 1][i].animMode = ANIM_MODE_STOP;
	}

	m_useFlg = 1;
	m_actionNo = ePlayerStandby;
	m_moveCount = ANIME_INTERVAL_P_WAITING;
	m_direction = DIRECTION_RIGHT;
	m_anim.setAnimData(g_waitAnim[m_direction - 1]);

	m_speed.x = 0;
	m_speed.y = 0;
}

int16_t Player::action()
{
	int16_t gameClearFlg = TRUE; // ゲーム終了フラグ 一旦終了でセット
	int16_t nowPlayerUseBmp, nowPlayerHeight, nowPlayerWidth, nowOffsetWidth, nowOffsetHeight;

	// --- アクションで分岐
	switch (m_actionNo) {
		// --- とりあえず最初の一回
	case ePlayerBlank:
		m_actionNo++;
		break;

		// --- スタンバイ
	case ePlayerStandby:
		if (g_key.IsPress(KeyManager::Left)) {
			// 初回入力処理
			m_speed.x = -2;
			m_positionG.x -= 2;
			m_direction = DIRECTION_LEFT;
			m_moveCount--;

			m_anim.setAnimData(g_walkAnim[m_direction - 1]);
			m_actionNo = ePlayerMoveLeft;

		}
		else if (g_key.IsPress(KeyManager::Right)) {
			// 初回入力処理
			m_speed.x = 2;
			m_direction = DIRECTION_RIGHT;
			m_moveCount--;

			m_anim.setAnimData(g_walkAnim[m_direction - 1]);
			m_actionNo = ePlayerMoveRight;

		}
		else {
			// キー未入力 立ちアニメ進行ループ
			m_moveCount--;
			if (m_moveCount <= 0) {
				m_moveCount = ANIME_INTERVAL_P_WAITING;
			}
		}
		break;

		// --- 左移動
	case ePlayerMoveLeft:
		if (g_key.IsPress(KeyManager::Left)) {
			m_speed.x = -2;
			m_moveCount--;
			if (m_moveCount <= 0) {
				m_moveCount = ANIME_INTERVAL_P_WALKING;
				m_anim.setAnimData(&g_walkAnim[m_direction - 1][4]);		// 歩きアニメの最後を指定
				m_actionNo = ePlayerStandby;
			}
		}
		else if (g_key.IsRelease(KeyManager::Left)) {
			m_actionNo = ePlayerStandby;
			m_moveCount = ANIME_INTERVAL_P_WAITING;
			m_direction = DIRECTION_LEFT;
			m_anim.setAnimData(g_waitAnim[m_direction - 1]);
			m_speed.x = 0;
		}
		break;

		// --- 右移動
	case ePlayerMoveRight:
		if (g_key.IsPress(KeyManager::Right)) {
			m_speed.x = 2;
			m_moveCount--;
			if (m_moveCount <= 0) {
				m_moveCount = ANIME_INTERVAL_P_WALKING;
				m_anim.setAnimData(&g_walkAnim[m_direction - 1][4]);
				m_actionNo = ePlayerStandby;
			}
		}
		else if (g_key.IsRelease(KeyManager::Right)) {
			m_actionNo = ePlayerStandby;
			m_moveCount = ANIME_INTERVAL_P_WAITING;
			m_direction = DIRECTION_RIGHT;
			m_anim.setAnimData(g_waitAnim[m_direction - 1]);
			m_speed.x = 0;
		}
		break;

		// --- ジャンプ上昇中
	case ePlayerJumpUp:
		m_speed.y += JUMP_GRAVITY;
		if (m_speed.y > 0) {
			m_anim.setAnimData(&g_jumpAnim[m_direction - 1][1]);
			m_actionNo = ePlayerJumpDown;
		}
		break;

		// --- ジャンプ下降中
	case ePlayerJumpDown:
		m_speed.y += JUMP_GRAVITY;
		break;

		// プレイヤーダメージ状態
	case ePlayerDmg:
		m_speed.y += JUMP_GRAVITY;

		// 横方向の速度を減衰（徐々に止まる）
		if (m_speed.x > 0) {
			m_speed.x -= 0.2;
			if (m_speed.x < 0) m_speed.x = 0;
		}
		else if (m_speed.x < 0) {
			m_speed.x += 0.2;
			if (m_speed.x > 0) m_speed.x = 0;
		}
		break;

		// プレイヤー爆発後
	case ePlayerExplodeAfter:
		m_useFlg = 0;
		break;
	}

	// ジャンプは途中行動からできるパターンが多いのでここでキー入力チェック
	if (m_actionNo != ePlayerJumpUp && m_actionNo != ePlayerJumpDown && m_actionNo != ePlayerDmg) {
		if (g_key.IsTrigger(KeyManager::Up)) {
			// 初回入力処理
			m_speed.y = JUMP_POWER;
			m_moveCount--;

			m_anim.setAnimData(g_jumpAnim[m_direction - 1]);
			m_actionNo = ePlayerJumpUp;

			/*			// ジャンプエフェクトのデータセット
						g_ptrCharaArray[JUMPEFFECT_L_ID]->setActionNo(eEffectJump);
						g_ptrCharaArray[JUMPEFFECT_L_ID]->setUseFlg(1);
						g_ptrCharaArray[JUMPEFFECT_L_ID]->setPositionX(m_positionG.x - (CHARA_SIZE_W / 2));
						g_ptrCharaArray[JUMPEFFECT_L_ID]->setPositionY(m_positionG.y + (CHARA_SIZE_H / 2));
						g_effect[EFFECT_ARRAY_JUMP_L].m_anim.setAnimData(g_jumpEffectAnim[DIRECTION_LEFT - 1]); // 1

						g_ptrCharaArray[JUMPEFFECT_R_ID]->setActionNo(eEffectJump);
						g_ptrCharaArray[JUMPEFFECT_R_ID]->setUseFlg(1);
						g_ptrCharaArray[JUMPEFFECT_R_ID]->setPositionX(m_positionG.x + JUMPEFFECT_FIXOFFSET_R);
						g_ptrCharaArray[JUMPEFFECT_R_ID]->setPositionY(m_positionG.y + (CHARA_SIZE_H / 2));
						g_effect[EFFECT_ARRAY_JUMP_R].m_anim.setAnimData(g_jumpEffectAnim[DIRECTION_RIGHT - 1]); // 0
			*/
		}
	}

	// 移動量計算
	m_positionG.x += m_speed.x;
	m_positionG.y += m_speed.y;


	// ---- clamp X 
	const double halfW = (double)(CHARA_SIZE_W / 2);

	if (m_positionG.x < halfW) {
		m_positionG.x = halfW;
	}
	if (m_positionG.x > (double)WINDOW_W - halfW) {
		m_positionG.x = (double)WINDOW_W - halfW;
	}

	// 着地チェック
	if ((m_actionNo == ePlayerJumpDown || m_actionNo == ePlayerDmg) &&
		(m_positionG.y >= (double)(WINDOW_H - GRANDFIXOFFSET - (CHARA_SIZE_H / 2)))) {
		m_actionNo = ePlayerStandby;
		m_moveCount = ANIME_INTERVAL_P_WAITING;
		m_anim.setAnimData(g_waitAnim[m_direction - 1]);
		m_speed.x = 0;
		m_speed.y = 0;
	}

	// アニメーション進行処理
	m_anim.playAnim();

	// プレイヤーのセット(ここでなんの画像を出すかをセットする：毎フレーム必要)
	// プレイヤーの画像を出したくないときはここを通さない
	if (m_actionNo != ePlayerExplodeAfter) {
		nowPlayerUseBmp = BMP_ID_PLAYER;
		nowPlayerHeight = CHARA_SIZE_H;
		nowPlayerWidth = CHARA_SIZE_W;
		nowOffsetWidth = nowPlayerWidth / 2;
		nowOffsetHeight = nowPlayerHeight / 2;
	}
	else {
		nowPlayerUseBmp = 0;
	}


	// 描画するためのスプライト配列に格納
	if (nowPlayerUseBmp) {
		g_sprite[0].setSprite
		(
			nowPlayerUseBmp,
			(int)m_positionG.x - nowOffsetWidth,
			(int)m_positionG.y - nowOffsetHeight,
			m_anim.getNowAnim()->cutRect.left,
			m_anim.getNowAnim()->cutRect.top,
			nowPlayerWidth,
			nowPlayerHeight
		);
	}

	return(false);
}

