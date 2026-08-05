#pragma once
#include "enemybase.h"
#include "sounditemoneshot.h"

class BossBase : public EnemyBase
{
public:
	BossBase();            // コンストラクタ
	virtual ~BossBase();   // デストラクタ

	virtual void Input() override;		// 入力
	virtual void Process()override;	// 計算
	virtual void Draw(MATRIX mView)override;	// 描画
protected:
	int _cgBoss[_PT_ENEMY_ALLNUM_]; // ボスの画像ID

	SoundItemOneShot* _voicestrike; // 攻撃ボイス
	SoundItemOneShot* _voicedshot; // ダメージボイス2（大ダメージ用）
	SoundItemOneShot* _voicedamage; // ダメージボイス1
	SoundItemOneShot* _voicedeath; // 死亡ボイス
};

