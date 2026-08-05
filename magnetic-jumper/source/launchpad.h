#pragma once
#include "charabase.h"

namespace
{
	static constexpr auto UP_LAUNCH_PAD = 0;			// 上向き発射台
	static constexpr auto DOWN_LAUNCH_PAD = 1;			// 下向き発射台
	static constexpr auto RIGHT_LAUNCH_PAD = 3;			// 右向き発射台
	static constexpr auto LEFT_LAUNCH_PAD = 2;			// 左向き発射台
}

namespace
{
	static constexpr auto CG_LAUNCH_PAD = 4;			// 上向き発射台画像
}

class LaunchPad : public CharaBase
{
public:
	explicit LaunchPad();								// コンストラクタ
	virtual ~LaunchPad();								// デストラクタ

	virtual void Input() override;						// 入力
	virtual void Process()override;						// 処理
	virtual void Draw(MATRIX mView)override;			// 描画

	void OnTriggered();									// 発動

protected:
	int _hIdle[3] = { -1, -1, -1 };						// 待機画像
	int _hShot[3] = { -1, -1, -1 };						// 発動画像
	int _seq[5] = { 0, 1, 2, 1, 0 };					// 発動アニメのコマ順

	// アニメーション
	bool _playingShot;									// 発動アニメ再生中
	int  _frameIndex;									// アニメのコマ番号
	int  _tick;											// 経過フレーム
	int  _frameTicks;									// 1コマあたりのフレーム数
	int  _drawW;										// 描画幅
	int  _drawH;										// 描画高さ

	SoundItemSE* _seTrigger;							// 発動SE

	int _cgLaunchPad[CG_LAUNCH_PAD];					// 発射台画像
};


