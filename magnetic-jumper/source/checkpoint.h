#pragma once
#include "scenegameUI.h"

namespace
{
	static const int CHECKPOINT_STATE_NUM = 2;								// チェックポイントの状態数（0:OFF, 1:ON）
	static const int CHECKPOINT_ANIM_FRAMES = 60;							// フレーム数
	static const int CHECKPOINT_FRAME_W = 96;								// 1フレームの幅
	static const int CHECKPOINT_FRAME_H = 192;								// 1フレームの高さ
	static const int CHECKPOINT_DIV_X = 60;									// 横分割数
	static const int CHECKPOINT_DIV_Y = 1;									// 縦分割数
}

class CheckPoint : public SceneGameUI
{
public:
	CheckPoint();															// コンストラクタ
	virtual ~CheckPoint();													// デストラクタ
	virtual void Process()override;											// 計算処理
	virtual void Draw(MATRIX mView)override;								// 描画処理

	void Activate();														// 有効化（ON）
	void Deactivate();														// 無効化（OFF）
	bool IsActivated() const;												// 状態取得

protected:
	int _cgCheckPoint[CHECKPOINT_STATE_NUM][CHECKPOINT_ANIM_FRAMES];		// チェックポイント画像の読み込み
	int _animframe;															// アニメーションフレーム
	int _animcnt;															// アニメーションカウント
	int _animwait;															// アニメーションの待機時間
};

