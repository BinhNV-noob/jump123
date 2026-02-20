/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
	FILE  : Enemy.h
	+ ------ Explanation of file --------------------------------------------------------------------------
	敵クラスの宣言部
	CharaBaseクラスを継承して作成
	落下してくる敵の動作を管理する
+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */

#ifndef ENEMY_CLASS_H
#define ENEMY_CLASS_H

// 敵のアクション状態
enum EnemyActionName {
	eEnemyBlank = -1,
	eEnemyFalling,      // 落下中
	eEnemyExploding,    // 爆発中
	eEnemyDead,         // 死亡
};

// --- クラスの宣言
class Enemy : public CharaBase {
public:
	Enemy();
	~Enemy();

	void init();
	int16_t action();           // --- アクション

	// 回転角度の管理
	float getRotation() { return m_rotation; }
	void setRotation(float deg) { m_rotation = deg; }
	void addRotation(float deg) { m_rotation += deg; }

	Animation m_anim;           // アニメーションの処理をする専用のインスタンス

private:
	float m_rotation;           // 回転角度（度数法）
};

#endif // ENEMY_CLASS_H