#pragma once
#include "enemybase.h"

class SceneGameMain;

class Enemy1NoMove final : public EnemyBase
{
public:
	explicit Enemy1NoMove(SceneGameMain* scenegamemain);	// コンストラクタ
	virtual ~Enemy1NoMove();								// デストラクタ
	virtual void Input()override;							// 入力
	virtual void Process()override;							// 処理
	virtual void Draw(MATRIX mView)override;				// 描画
protected:
    SceneGameMain* _scenegamemain;							// SceneGameMainへのポインタ
};

