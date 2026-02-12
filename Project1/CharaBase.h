
/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/

	FILE	: CharaBase.h
	NAME	: kz-matsu

+ ------ Explanation of file --------------------------------------------------------------------------

	キャラクタのベースとなるクラス

		--- 主な使い方 ---
		キャラクタのベースになる、ここからプレイヤーやエネミーを派生させる

+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */

// クラスの宣言
class CharaBase : public Object
{
public:
	CharaBase();
	~CharaBase();

	virtual void init();
	double getPositionX() { return m_positionG.x; };
	double getPositionY() { return m_positionG.y; };
	void setPositionX(double num) { m_positionG.x = num; };
	void setPositionY(double num) { m_positionG.y = num; };
	void addPositionX(double num) { m_positionG.x += num; };
	void addPositionY(double num) { m_positionG.y += num; };

	double getSpeedX() { return m_speed.x; };
	double getSpeedY() { return m_speed.y; };
	void setSpeedX(double num) { m_speed.x = num; };
	void setSpeedY(double num) { m_speed.y = num; };

	int16_t getdrawPriority() { return m_drawPriority; };
	void setdrawPriority(int16_t num) { m_drawPriority = num; };

	int16_t getUseFlg(void) { return m_useFlg; };
	void setUseFlg(int16_t num) { m_useFlg = num; };

	int16_t getActionNo() { return m_actionNo; };
	void setActionNo(int16_t num) { m_actionNo = num; };

	int16_t getMoveCount() { return m_moveCount; };
	void setMoveCount(int16_t num) { m_moveCount = num; };

	int16_t getSpriteId() { return m_spriteId; };
	void setSpriteId(int16_t num) { m_spriteId = num; };

	int16_t getdirection() { return m_direction; };
	void setdirection(int16_t num) { m_direction = num; };


	int16_t setGPoint(int16_t arg_gX, int16_t arg_gY);	// --- グローバル座標のセット

	virtual int16_t action() = 0;


protected:
	PDOUBLE	m_positionG;		 // グローバル座標
	PDOUBLE m_speed;			 // 移動スピード
	int		m_useFlg = 0; // 使用フラグ
	int		m_actionNo = 0; // アクション番号
	int		m_moveCount = 0; // 移動カウント
	int		m_drawPriority = 0; // 描画優先度
	int		m_spriteId = 0; // スプライト管理ID
	int		m_direction = 0; // キャラの向き
};

