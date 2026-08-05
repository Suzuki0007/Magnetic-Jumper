#pragma once
#include "effect.h"

class SitemEffect : public Effect
{
public:
	explicit SitemEffect();							// コンストラクタ
	virtual ~SitemEffect();							// デストラクタ
	virtual void Process() override;				// 処理
	virtual void Draw(MATRIX mView) override;		// 描画
};

