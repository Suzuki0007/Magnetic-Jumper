#pragma once
#include "scenegameUI.h"

namespace
{
	static constexpr int AnimFrame = 60;
}

class Goal : public SceneGameUI
{
public:
	Goal();														// コンストラクタ
	virtual ~Goal();											// デストラクタ
	virtual void Process();										// 更新処理
	virtual void Draw(Player* player, const MATRIX& mView);		// 描画処理

protected:
	// アニメーション
	int _cgGoalFrames[AnimFrame];								// ゴールの画像
	int _animFrame;												// 現在のアニメーションフレーム
	int _animWait;												// フレーム待ち時間
	int _animCnt;												// アニメーションカウンタ
};

