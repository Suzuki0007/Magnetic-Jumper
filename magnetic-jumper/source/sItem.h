#pragma once
#include "charabase.h"


class Sitem : public CharaBase
{
public:
	Sitem();
	virtual~Sitem();
	virtual void Input()override;             // 入力
	virtual void Process()override;           // 計算処理
	virtual void Draw(MATRIX mView)override;             // 描画

protected:
	
private:
	// 画像とアニメーション
	static constexpr int kAnimFrames = 30;
	int _cgSitem[kAnimFrames];
	int _animFrame;      // 0..59
	int _animWait;       // 何フレームごとに切り替えるか
	int _animCnt;        // カウンタ
};