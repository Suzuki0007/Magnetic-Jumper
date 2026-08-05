#pragma once	// .hの先頭に記述。#includeでこのファイルを何度読み込みしても、1度しか読み込まない
#include "SceneBase.h"
#include "UIScore.h"
#include "UIPosBar.h"
#include "UILife.h"


class SceneDevUI : public SceneBase {
public:
	SceneDevUI();			// コンストラクタ
	virtual ~SceneDevUI();	// デストラクタ

	void	Input() override;	// 入力
	void	Process() override;	// 計算
	void	Draw() override;	// 描画

protected:
	int		_score;
	int		_pos, _posMin, _posMax;
	int		_life;


	UIScore	_uiScore;
	UIPosBar _uiPosBar;
	UILife	_uiLife;
};

