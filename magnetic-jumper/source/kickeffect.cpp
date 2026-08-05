#include "kickeffect.h"
#include "framedata.h"
#include "motiondata.h"
#include "mydraw.h"
#include <cmath>


// コンストラクタ
KickEffect::KickEffect()
{
	_pos = VGet(0, 0, 0);																		// 配置座標
	_use = true;																				// 使用中ならtrue, 使用していないならfalse
	_motcnt = 0;																				// モーションカウンタ
	_animcnt = 0;																				// アニメーションカウンタ
	_motId = PT_EFFECT_R_KICK;																	// モーションID
	_speed = 0;																					// 移動速度
	_useDirection = true;																		// 方向ベクトルを使用しない

	LoadDivGraph("res/Effect/EF_kick.png", 10, 10, 1, 579, 387, &_cgEffect[PT_EFFECT_KICK]);	// キックエフェクト画像の読み込み
}

// デストラクタ
KickEffect::~KickEffect()
{
	//何もしない
}

// 計算
void KickEffect::Process()
{
	int motChg = -1;																			// モーション変更 -1なら変更なし
	// モーションID
	switch(_motId)
	{
		case PT_EFFECT_R_KICK:																	// 右向きキックエフェクト
		case PT_EFFECT_L_KICK:																	// 左向きキックエフェクト
		{
			// 使うかどうか？
			if(_use == true)
			{
				// 弾が使用中の場合の処理
				if(_useDirection)
				{
					_pos.x += _speed * _dirX;													// X方向ベクトルによる移動
					_pos.y += _speed * _dirY;													// Y方向ベクトルによる移動
				}
				else
				{
					// 従来の左右移動
					if(_arrow < 0)
					{
						// 左向きの弾
						_pos.x -= _speed;														// 弾のX座標を移動
						_motId = PT_EFFECT_L_KICK;												// モーションIDを左向きに
					}
					else
					{
						// 右向きの弾
						_pos.x += _speed;														// 弾のX座標を移動
						_motId = PT_EFFECT_R_KICK;												// モーションIDを右向きに
					}
				}
			}
			break;
		}
	}

	// モーションは変更されないか？
	if(motChg == -1 || motChg == _motId)
	{
		_animcnt++;																				// アニメーションカウンタを進める
		// アニメーションカウンタがフレーム数を超えたか？
		if(_animcnt >= tblMotion[_motId].item[_motcnt].frameCnt)
		{
			_motcnt++;																			// モーションカウンタを進める
			_animcnt = 0;																		// アニメーションカウンタを0に戻す
			int loop = 1;																		// ループ用
			// ループするか？
			while(loop == 1)
			{
				switch(tblMotion[_motId].item[_motcnt].frameId)									// どのモーションコマンドか？
				{
					case CHARA_MOTION_CMD_DELETE:												// エフェクト削除
					{
						_use = false;															// 使用しない
						loop = 0;																// ループ終了
						break;
					}
					default:																	// デフォルト
					{
						loop = 0;																// ループ終了
					}
				}
			}
		}
	}

	// モーション変更があるか？
	if(motChg != -1 && motChg != _motId)
	{
		ChangeMotion(motChg);																	// モーション変更
	}
}

// 描画
void KickEffect::Draw(MATRIX mView)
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
		// 方向ベクトルが0でないなら角度を計算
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
		// 方向ベクトルが0でないなら角度を計算
		if(std::fabs(dirX) > 1e-6f || std::fabs(dirY) > 1e-6f)														// ほぼ0(0.000001)でないなら
		{
			angle = std::atan2(dirY, dirX);																			// 向きを計算
		}
		MyDrawTurnModiGraph(mView, world, 1.f, angle, tblFrame[frameId].w, tblFrame[frameId].h, _cgEffect[cgId]);	// 描画
	}
}
