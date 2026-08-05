#include "Camera.h"
#include "mymath.h"
#include "winmain.h"

// コンストラクタ
Camera::Camera()
{
	_pos = VGet(SCREEN_W / 2, SCREEN_H / 2, 0);			// カメラの位置。world座標で
	_lookat = VGet(SCREEN_W / 2, SCREEN_H / 2, 0);		// カメラの注視点。画面のここを中心に、拡大/回転をする
	_camControl = 0;									// カメラ操作するなら1
	_scale = 1.0f;										// カメラの拡大率
	_rotate = 0.0f;										// カメラの回転（degree)
	_mView = MGetIdent();								// View行列を単位行列で初期化
	_rcLimit = { 0, 0, 0, 0 };							// リミット矩形を初期化
}

// デストラクタ
Camera::~Camera() 
{
	// 何もしない
}

// 処理
void Camera::Process()
{
	// 位置がリミットを超えないように（回転は加味せず）
	float left, top, right, bottom;
	left = _rcLimit.x + _lookat.x / _scale;							// 拡大率を考慮して注視点からの距離を変える
	right = (_rcLimit.x + _rcLimit.w) - _lookat.x / _scale;			// 拡大率を考慮して注視点からの距離を変える
	top = _rcLimit.y + _lookat.y / _scale;							// 拡大率を考慮して注視点からの距離を変える
	bottom = (_rcLimit.y + _rcLimit.h) - _lookat.y / _scale;		// 拡大率を考慮して注視点からの距離を変える
	_pos.x = Clamp(left, right, _pos.x);							// Clampでリミット内に収める
	_pos.y = Clamp(top, bottom, _pos.y);							// Clampでリミット内に収める


	// View行列の生成
	MATRIX m = MGetTranslate(VScale(_pos, -1));						// カメラ位置を*-1する
	m = MMult(m, MGetScale(VGet(_scale, _scale, 1)));				// Z方向の倍率は1のまま
	m = MMult(m, MGetRotZ(DegToRad(_rotate)));						// 2Dでx,yを回転させるには、3DならZ軸回転になる
	m = MMult(m, MGetTranslate(_lookat));							// 注視点分ずらす
	_mView = m;														// View行列
}
