#pragma once
#include "effect.h"

class DashingEffect : public Effect
{
public:
	DashingEffect();								// コンストラクタ
	virtual ~DashingEffect();						// デストラクタ
	virtual void Process() override;				// 計算
	virtual void Draw(MATRIX mView) override;		// 描画
};


