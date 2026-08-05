#pragma once
#include "enemybase.h"

class SceneGameMain;                            // SceneGameMainの前方宣言

class Enemy : public EnemyBase
{
public:
    Enemy(SceneGameMain* scene);                // コンストラクタ
    virtual ~Enemy();                           // デストラクタ

    virtual void Input() override;		        // 入力処理
    virtual void Process()override;             // 計算処理
    virtual void Draw(MATRIX mView)override;    // 描画処理
protected:
    bool _request_turn;                          // 方向転換フラグ
	SceneGameMain* _sceneGameMain;              // SceneGameMainのポインタ
};