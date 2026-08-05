#pragma once
#include "enemybase.h"
#include "scenegamemain.h"

class SceneGameMain; // 前方宣言

class Enemy2 : public EnemyBase
{
public:
	explicit Enemy2(SceneGameMain* scene);		// コンストラクタ(暗黙の型変換を防ぐためexplicitをつける)
	virtual ~Enemy2();							// デストラクタ
	virtual void Input() override;				// 入力
	virtual void Process()override;				// 処理
	virtual void Draw(MATRIX mView)override;	// 描画

protected:
	SceneGameMain* _scenegamemain; // メンバー変数の追加
};
