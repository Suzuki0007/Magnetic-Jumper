#pragma once
#include "charabase.h"

class BossBullet : public CharaBase
{
	public:
	BossBullet();			// コンストラクタ
	virtual ~BossBullet();	// デストラクタ
	virtual void Input() override;	// 入力
	virtual void Process() override;	// 計算
	virtual void Draw(MATRIX mView) override;	// 描画

	// 発射時に設定するマーカーの表示位置（プレイヤーの座標）
	void SetTargetPos(const VECTOR& pos) { _targetPos = pos; _hasTargetPos = true; }
protected:
	int _cgBossBullet[_PT_EFFECT_ALLNUM_]; // 弾画像
	// マーカー用
	int    _cgMarker = -1;
	VECTOR _targetPos = { 0.0f, 0.0f, 0.0f };
	bool   _hasTargetPos = false;
};

