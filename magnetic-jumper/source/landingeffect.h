#pragma once
#include "effect.h"

class LandingEffect : public Effect
{
public:
	LandingEffect();							// コンストラクタ
	virtual ~LandingEffect();					// デストラクタ
	virtual void Process() override;			// 計算
	virtual void Draw(MATRIX mView) override;	// 描画
};