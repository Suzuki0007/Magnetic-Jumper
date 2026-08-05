#pragma once
#include "effect.h"

class KickEffect : public Effect
{
	public:
	KickEffect();									// コンストラクタ
	virtual ~KickEffect();							// デストラクタ
	virtual void Process() override;				// 計算
	virtual void Draw(MATRIX mView) override;		// 描画
};
