
/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/

	FILE	: Sprite.h
	NAME	: kz-matsu

+ ------ Explanation of file --------------------------------------------------------------------------

	スプライトの描画を行うクラス

		--- 主な使い方 ---
		インスタンス１つで１枚のビットマップを描画する。
		基本的な流れとしてはsetSprite→draw→clearSprite→次フレームとなる。
		個別にセットしたい場合は各メンバへの対応メソッドを使用する。

		例・スプライトクラスの基本的な流れ
		インスタンス.setSprite( 0 , 128 , 96 , 0 , 0 , 64 , 64 ) ;
		インスタンス.draw( ) ;
		インスタンス.clearSprite( ) ;

		例・２倍での表示を行いたい場合
		インスタンス.srtScaleXY( 2.0 , 2.0 ) ;

		例・アルファ５０％で表示を行いたい場合
		インスタンス.setAlpha( 128 ) ;

		例・45度回転させたいとき
		インスタンス.setRotate( 45.0f ) ;

+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */

// --- クラスの宣言
class Sprite
{
public:
	Sprite();
	~Sprite();
	int16_t setSprite(int16_t arg_bmpNo, int16_t arg_x, int16_t arg_y, int32_t arg_u, int32_t arg_v, int16_t arg_w, int16_t arg_h);
	int16_t clearSprite();
	int16_t setFlg(int16_t arg_flg);
	int16_t selectBmp(int16_t arg_bmpNo);
	int16_t setPos(int16_t arg_x, int16_t arg_y);
	int16_t setUV(int16_t arg_u, int16_t arg_v);
	int16_t setWH(int16_t arg_w, int16_t arg_h);
	int16_t setScaleFlg(int16_t arg_scaleFlg);
	int16_t setScaleXY(float arg_scaleX, float arg_scaleY);
	int16_t setAlphaFlg(int16_t arg_alphaFlg);
	int16_t setAlpha(int8_t arg_alpha);
	int16_t setRotateFlg(int16_t arg_rotateFlg);
	int16_t setRotate(float arg_degree);
	int16_t draw();
private:
	int16_t m_useFlg;		// --- 使用フラグ
	int16_t m_bmpNo;		// --- テーブル番号
	int16_t m_x, m_y;		// --- 描画座標（左上）
	int16_t m_u, m_v;		// --- 切り出し座標
	int16_t m_w, m_h;		// --- 切り出し幅高さ
	int16_t m_scaleFlg;	// --- スケール使用フラグ
	float m_scaleX, m_scaleY;		// --- 倍率
	int16_t m_alphaFlg;	// --- 半透明使用フラグ
	int8_t m_alpha;		// --- 半透明の値
	int16_t m_rotateFlg;	// --- 回転使用フラグ
	float m_degree;	// --- 回転の角度（度数法）
};







