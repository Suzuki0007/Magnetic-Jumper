#pragma once
#include "charabase.h"

class Dfloor :public CharaBase
{
public:

    Dfloor();             // ← コンストラクタ宣言
    virtual ~Dfloor();       // デストラクタ

    virtual void Input()override ;		     // 入力
    virtual void Process()override;          // 計算
    virtual void Draw(MATRIX mView)override; // 描画

protected:
    int _cgDlfoor;     //画像

    // 追加: 消失/点滅/出現の状態管理
        // 0: Visible(表示&ダメージあり), 1: Invisible(非表示&ダメージなし), 2: Blink(点滅&ダメージなし)
    int _state;
    int _stateFrame;   // 各状態で経過したフレーム数
};


