#pragma once
#include "bossbase.h"

class SceneGameMain; // 前方宣言

class Boss1 : public BossBase
{
	public:
	Boss1(SceneGameMain* scene);			// コンストラクタ
	virtual ~Boss1();	// デストラクタ
	virtual void Input()override;	// 入力
	virtual void Process()override;	// 計算
	virtual void Draw(MATRIX mView)override;	// 描画

	void SetBoss1Damage(); // ダメージ処理
protected:
	SceneGameMain* _scenegamemain;
};

