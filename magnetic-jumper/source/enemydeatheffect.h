#pragma once
#include "effect.h"

class EnemyDeathEffect : public Effect
{
public:
	EnemyDeathEffect();						// コンストラクタ
	~EnemyDeathEffect();					// デストラクタ
	void Process() override;				// 計算処理
	void Draw(MATRIX mView) override;		// 描画
};

