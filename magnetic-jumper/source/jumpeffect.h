#pragma once
#include "effect.h"

class JumpEffect : public Effect
{
public:
	JumpEffect();						// コンストラクタ
	~JumpEffect();						// デストラクタ
	void Process() override;			// 処理
	void Draw(MATRIX mView) override;	// 描画
};
