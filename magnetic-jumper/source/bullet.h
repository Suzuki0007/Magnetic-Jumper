#pragma once
#include "charabase.h"

class Bullet : public CharaBase
{
public:
	Bullet();												// コンストラクタ
	virtual ~Bullet();										// デストラクタ
	virtual void Input() override;							// 入力処理
	virtual void Process() override;						// 計算処理
	virtual void Draw(MATRIX mView) override;				// 描画処理

	void SetUseDirection(bool f) { _useDirection = f; }		// 方向を使用するかどうか設定

	void UpdateCollisionRect();								// 当たり判定をフレームから取り出す
protected:
	int _cgBullet[_PT_EFFECT_ALLNUM_];						// 弾画像
};