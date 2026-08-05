#pragma once
#include "effect.h"

class DamageEffect : public Effect
{
public:
	DamageEffect();						// コンストラクタ
	virtual ~DamageEffect();			// デストラクタ
	virtual void Process() override;	// 処理
	virtual void Draw() ;				// 描画
};

