#pragma once
#include "effect.h"

class LifeEffect : public Effect
{
public:
	explicit LifeEffect();							// コンストラクタ
	virtual ~LifeEffect();							// デストラクタ
	virtual void Process() override;				// 処理
	virtual void Draw(MATRIX mView) override;		// 描画
};
