#pragma once
#include "charabase.h"

class Effect : public CharaBase
{
public:
	Effect();														// コンストラクタ
	virtual ~Effect();												// デストラクタ

	virtual void Process() override;								// 計算処理
	virtual void Draw(MATRIX mView) override;						// 描画

	void SetEffect(VECTOR pos, int type, int arrow, bool use);		// エフェクトの設定
	void SetNoArrowEffect(VECTOR pos, int motId, bool use);			// エフェクト(Arrowなし)の設定

	void DeleteEffect() { _use = false; }							// エフェクト削除

protected:
	int _cgEffect[_PT_EFFECT_ALLNUM_];								// エフェクト画像
};

