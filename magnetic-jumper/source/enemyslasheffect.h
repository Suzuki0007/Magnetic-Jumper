#pragma once
#include "effect.h"

class EnemySlashEffect : public Effect
{
public:
	EnemySlashEffect();						// コンストラクタ
	~EnemySlashEffect();					// デストラクタ
	void Process() override;				// 処理
	void Draw(MATRIX mView) override;		// 描画
};

