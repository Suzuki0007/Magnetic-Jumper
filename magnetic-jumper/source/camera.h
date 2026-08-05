#pragma once
#include "DxLib.h"
#include "mymath.h"

class Camera
{
public:
	explicit Camera();										// コンストラクタ
	~Camera();												// デストラクタ
	
	void	Process();										// 処理
	MATRIX	GetViewMatrix() const { return _mView; }		// View行列

	int _camControl;										// カメラ操作するなら1
	MATRIX	_mView;											// View行列
	VECTOR	_pos;											// カメラの位置。world座標で
	VECTOR	_lookat;										// カメラの注視点。画面のここを中心に、拡大/回転をする
	float	_scale;											// カメラの拡大率
	float	_rotate;										// カメラの回転（degree)

	MYRECT	_rcLimit;										// world座標でリミット設定
};
