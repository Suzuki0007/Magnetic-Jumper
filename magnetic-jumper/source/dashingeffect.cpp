#include "dashingeffect.h"
#include "framedata.h"
#include "motiondata.h"
#include "mydraw.h"
#include <cmath>

// コンストラクタ
DashingEffect::DashingEffect()
{
	_pos = VGet(0, 0, 0);																		// 配置座標
	_use = true;																				// 使用中ならtrue, 使用していないならfalse
	_motcnt = 0;																				// モーションカウンタ
	_animcnt = 0;																				// アニメーションカウンタ
	_motId = PT_EFFECT_R_DASH;																	// モーションID
	_speed = 0;																					// 移動速度
	_useDirection = true;																		// 方向ベクトル
	_dirX = 1.0f;																				// X方向ベクトル
	_dirY = 0.0f;																				// Y方向ベクトル

	LoadDivGraph("res/Effect/EF_Dashx.png", 11, 11, 1, 350, 192, &_cgEffect[PT_EFFECT_DASH]);	// ダッシュエフェクト画像の読み込み
}

// デストラクタ
DashingEffect::~DashingEffect()
{
	//何もしない
}

// 処理
void DashingEffect::Process()
{
	int motChg = -1;														// モーション変更 -1なら変更なし

	// モーションID
	switch(_motId)
	{
		case PT_EFFECT_R_DASH:												// 右向きダッシュエフェクト
		case PT_EFFECT_L_DASH:												// 左向きダッシュエフェクト
		{
			// 使うかどうか？
			if(_use == true)
			{
				// エフェクトが使用中の場合の処理
				if(_useDirection)
				{
					float len = std::sqrt(_dirX * _dirX + _dirY * _dirY);	// ベクトルの長さを計算
					// 長さが非常に小さい場合かどうか？
					if(len > 1e-6f)											// ほぼ0(0.000001)でないなら
					{
						_pos.x += _speed * (_dirX / len);					// X方向ベクトルによる移動
						_pos.y += _speed * (_dirY / len);					// Y方向ベクトルによる移動
					}
				}
				else
				{
					// 従来の左右移動
					// 向きが0未満なら左向き、0以上なら右向き
					if(_arrow < 0)
					{
						// 左向きの弾
						_pos.x -= _speed;									// エフェクトのX座標を移動
						_motId = PT_EFFECT_L_DASH;							// モーションIDを左向きに
						_dirX = -1.0f;										// X方向ベクトル
						_dirY = 0.0f;										// Y方向ベクトル
					}
					else
					{
						// 右向きの弾
						_pos.x += _speed;									// エフェクトのX座標を移動
						_motId = PT_EFFECT_R_DASH;							// モーションIDを右向きに
						_dirX = 1.0f;										// X方向ベクトル
						_dirY = 0.0f;										// Y方向ベクトル
					}
				}
			}
			break;
		}
	}

	// モーションは変更されないか？
	if(motChg == -1 || motChg == _motId)
	{
		_animcnt++;															// アニメーションカウンタを進める
		// アニメーションカウンタがフレーム数を超えたか？
		if(_animcnt >= tblMotion[_motId].item[_motcnt].frameCnt)
		{
			_motcnt++;														// モーションカウンタを進める
			_animcnt = 0;													// アニメーションカウンタを0に戻す
			int loop = 1;													// ループ用
			// ループするか？
			while(loop == 1)
			{
				switch(tblMotion[_motId].item[_motcnt].frameId)				// どのモーションコマンドか？
				{
					case CHARA_MOTION_CMD_DELETE:							// エフェクト削除
					{
						_use = false;										// 使用しない
						loop = 0;											// ループ終了
						break;
					}
					default:												// デフォルト
					{
						loop = 0;											// ループ終了
					}
				}
			}
		}
	}

	// モーション変更があるか？
	if(motChg != -1 && motChg != _motId)
	{
		ChangeMotion(motChg);												// モーション変更
	}
}

// 描画
void DashingEffect::Draw(MATRIX mView)
{
	// 使っているかどうか？
	if(!_use)
	{
		return;																										// 使用されていなければ何もしない
	}

	int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);												// フレームIDを取得
	// フレームが見つからないかどうか？
	if(frameId == -1) 
	{
		return;																										// 見つからなければ何もしない
	}

	int cgId = tblFrame[frameId].cgId;																				// 画像IDを取得
	int x, y;
	// 左右反転するかどうか？
	if(tblMotion[_motId].mirror_lr == 0)
	{
		// しない
		x = static_cast<int>(_pos.x - tblFrame[frameId].cx);														// X座標
		y = static_cast<int>(_pos.y - tblFrame[frameId].cy);														// Y座標
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);									// ワールド座標
		world.x += tblFrame[frameId].w / 2;																			// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように補正
		world.y += tblFrame[frameId].h / 2;																			// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように補正
		// 方向ベクトルから角度（radian）を計算
		float dirX = _dirX;																							// X方向ベクトル
		float dirY = _dirY;																							// Y方向ベクトル
		float angle = 0.0f;																							// 角度
		// 長さが非常に小さい場合かどうか？
		if(std::fabs(dirX) > 1e-6f || std::fabs(dirY) > 1e-6f)														// ほぼ0(0.000001)でないなら
		{
			angle = std::atan2(dirY, dirX);																			// 向きを計算
		}
		MyDrawModiGraph(mView, world, 1.f, angle, tblFrame[frameId].w, tblFrame[frameId].h, _cgEffect[cgId]);		// 描画
	}
	else
	{
		// する
		x = static_cast<int>(_pos.x - (tblFrame[frameId].w - tblFrame[frameId].cx));								// X座標
		y = static_cast<int>(_pos.y - tblFrame[frameId].cy);														// Y座標
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);									// ワールド座標
		world.x += tblFrame[frameId].w / 2;																			// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように補正
		world.y += tblFrame[frameId].h / 2;																			// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように補正
		// 方向ベクトルから角度（radian）を計算
		float dirX = _dirX;																							// X方向ベクトル
		float dirY = _dirY;																							// Y方向ベクトル
		float angle = 0.0f;																							// 角度
		// 長さが非常に小さい場合かどうか？
		if(std::fabs(dirX) > 1e-6f || std::fabs(dirY) > 1e-6f)														// ほぼ0(0.000001)でないなら
		{
			angle = std::atan2(dirY, dirX);																			// 向きを計算
		}
		MyDrawTurnModiGraph(mView, world, 1.f, angle, tblFrame[frameId].w, tblFrame[frameId].h, _cgEffect[cgId]);	// 描画
	}
}


