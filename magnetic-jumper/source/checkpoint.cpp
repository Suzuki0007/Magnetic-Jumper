#include "checkpoint.h"
#include "mydraw.h"

// コンストラクタ
CheckPoint::CheckPoint() : SceneGameUI()
{
	_pos = VGet(0, 0, 0);																		// 座標
	_rect = { 0, 0, 96, 192 };																	// 当たり判定矩形
	_use = false;																				// 使用中かどうか

	LoadDivGraph("res/gimmick/checkpoint1.png", 60, 60, 1, 96, 192, &_cgCheckPoint[0][0]);		// チェックポイントOFF
	LoadDivGraph("res/gimmick/checkpoint2.png", 60, 60, 1, 96, 192, &_cgCheckPoint[1][0]);		// チェックポイントON

	_animframe = 0;																				// アニメーションフレームの初期化
	_animcnt = 0;																				// アニメーションカウントの初期化
	_animwait = 1;																				// アニメーションの待機時間の初期化
}

// デストラクタ
CheckPoint::~CheckPoint()
{
	// チェックポイント画像の解放
	for(int s = 0; s < CHECKPOINT_STATE_NUM; ++s)
	{
		// 各状態の画像を解放
		for(int i = 0; i < CHECKPOINT_ANIM_FRAMES; ++i)
		{
			DeleteGraph(_cgCheckPoint[s][i]);			// チェックポイント画像を削除
		}
	}
}

// 有効化（ON）
void CheckPoint::Activate()
{
	_use = true;				// 使用する
}

// 無効化（OFF）
void CheckPoint::Deactivate()
{
	_use = false;				// 使用しない
}

// 状態取得
bool CheckPoint::IsActivated() const
{
	return _use != 0;			// 使用中かどうかを返す
}

// 計算処理
void CheckPoint::Process()
{
	// アニメーション進行
	if(_animcnt++ >= _animwait)							// アニメーションカウントが待機時間を超えた場合
	{
		_animcnt = 0;									// アニメーションカウントをリセット
		_animframe++;									// アニメーションフレームを進める
		// 最大フレーム数でループさせる
		if(_animframe >= CHECKPOINT_ANIM_FRAMES)		// アニメーションフレームが最大フレーム数を超えた場合
		{
			_animframe = 0;								// アニメーションフレームをリセット
		}
	}
}

// 描画処理
void CheckPoint::Draw(MATRIX mView)
{
	// アニメーション進行
	if(_animcnt++ >= _animwait)																		// アニメーションカウントが待機時間を超えた場合
	{
		_animcnt = 0;																				// アニメーションカウントをリセット
		_animframe++;																				// アニメーションフレームを進める
		if(_animframe >= CHECKPOINT_ANIM_FRAMES)													// 最大フレーム数でループさせる
		{
			_animframe = 0;																			// アニメーションフレームをリセット
		}
	}

	int x, y;
	x = static_cast<int>(_pos.x);																	// X座標
	y = static_cast<int>(_pos.y);																	// Y座標

	VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);						// ワールド座標
	world.x += 32;																					// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように補正
	world.y += 32;																					// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように補正

	// 状態に応じた現在フレームを描画
	int stateIndex = 0;
	// 使用中かどうかで状態を決定
	if(_use)																						// チェックポイントが有効な場合
	{
		stateIndex = 1;																				// チェックポイントON
	}
	else
	{
		stateIndex = 0;																				// チェックポイントOFF
	}
	int handle = _cgCheckPoint[stateIndex][_animframe];												// チェックポイント画像を取得
	MyDrawModiGraph(mView, world, 1.f, 0.f, CHECKPOINT_FRAME_W, CHECKPOINT_FRAME_H, handle);		// チェックポイント画像を描画

	// デバッグ表示: 当たり判定を表示する（_debugViewCollision が有効なとき）
	if(_debugViewCollision != 0)
	{
		// 弾の当たり判定矩形を描画
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
		{
			MYRECT rc;
			rc.x = static_cast<int>(_pos.x + _rect.x);
			rc.y = static_cast<int>(_pos.y + _rect.y);
			rc.w = _rect.w;
			rc.h = _rect.h;
			MyDrawBox(mView, rc.x, rc.y, rc.x + rc.w, rc.y + rc.h, GetColor(0, 255, 0), TRUE);
		}
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
}