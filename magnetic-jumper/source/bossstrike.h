#pragma once
#include "effect.h"

class BossStrike : public Effect
{
	public:
	BossStrike();								// コンストラクタ
	virtual ~BossStrike();						// デストラクタ
	virtual void Process() override;			// 処理
	virtual void Draw(MATRIX mView) override;	// 描画
};

