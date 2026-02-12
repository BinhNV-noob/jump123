
/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/

	FILE	: Animation.h
	NAME	: Teacher.K

+ ------ Explanation of file --------------------------------------------------------------------------

	アニメーションを制御するクラスと渡すべきデータ構造体の宣言

		--- 主な使い方 ---
		渡されたアニメーションデータを再生する。
		アニメーションデータ制作にはAnimationData構造体を使用する

+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */


// --- クラスの宣言
class Animation
{
public:
	Animation();
	~Animation();

	int16_t setAnimData(AnimationData* argp_animData);	// --- セット
	int16_t playAnim();		// --- 再生
	int16_t getAnimState();								// --- 情報の取得
	int16_t getAnimCnt();									// --- 何コマ目のアニメか取得
	void setAnimCnt(int16_t m_animCnt);									// --- アニメセット
	AnimationData* getNowAnim();						// --- 現在データの取得

private:
	AnimationData* mp_animData;		// --- 渡されたデータ
	AnimationData m_nowAnimData;		// --- 現在のデータ
	int16_t m_animState;					// --- 現在の状況
	int16_t m_animCnt;						// --- 何個目のアニメーションかのカウンタ
};
