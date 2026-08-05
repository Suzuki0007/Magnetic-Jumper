#pragma once
#include "effect.h"

class SceneGameMain;												// SceneGameMainクラスへの前方宣言
class Player;														// Playerクラスへの前方宣言

class Dasheffect : public Effect
{
public:
	Dasheffect(SceneGameMain* scenegamemain, int arrow);			// コンストラクタ
	virtual ~Dasheffect();											// デストラクタ

	virtual void Process() override;								// 処理
	virtual void Draw(MATRIX mView) override;						// 描画

protected:
	SceneGameMain* _sceneGameMain;									// SceneGameMainクラスのポインタ
	Player* _player;												// Playerクラスのポインタ
};


