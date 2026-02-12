
/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/

	FILE	: BackGround.h
	NAME	: kz-matsu

+ ------ Explanation of file --------------------------------------------------------------------------

	背景面の描画を行うクラス

		--- 主な使い方 ---
		インスタンス１つで１枚のビットマップを描画する。
		SelectBmpに背景用ビットマップテーブル内の描画したい番号で渡すことで、(０番目と決めておくとよい)
		描画にはDrawメソッドをフレームごとに呼び出すこと。

+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */

// --- クラスの宣言
class BackGround
{
public:
	BackGround();
	~BackGround();

	int16_t selectBmp(int16_t arg_bmpNo);
	int16_t setPosition(int16_t arg_x, int16_t arg_y);
	int16_t getBmpNo();
	int16_t draw();

	int16_t getm_x() {
		return m_x;
	}
	void setm_x(int16_t addnumber) {
		m_x = addnumber;
	}
	void addm_x(int16_t addnumber) {
		m_x += addnumber;
	}

private:
	int16_t m_bmpNo;
	int16_t m_x;
	int16_t m_y;
};







