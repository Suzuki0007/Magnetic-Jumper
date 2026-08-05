#pragma once
#include "scenebase.h"

class SceneIntroDuction : public SceneBase
{
public:
	explicit SceneIntroDuction();		// コンストラクタ
	virtual ~SceneIntroDuction();		// デストラクタ
	virtual void	Input()override;	// 入力
	virtual void	Process()override;	// 計算
	virtual void	Draw()override;		// 描画
protected:
	int _introductionmovie;				// 紹介ムービー
	int _cgskip;						// スキップボタン画像
	int _skip_x;						// スキップボタンX座標
	int _skip_y;						// スキップボタンY座標
	bool _skip;							// シナリオスキップフラグ
};

