#pragma once	// .hの先頭に記述。#includeでこのファイルを何度読み込みしても、1度しか読み込まない
#include "SceneBase.h"

class SceneResult : public SceneBase {
public:
	SceneResult();			// コンストラクタ
	virtual ~SceneResult();	// デストラクタ

	void	Input() override;	// 入力
	void	Process() override;	// 計算
	void	Draw() override;	// 描画

protected:

	int		_resultStep;		// リザルト表示の進行ステップ
	int		_resultStepCnt;		// 1ステップ内の進行カウンタ
	int		_resultFinish;		// リザルトを最後まで表示したら1になる

	int		_oldResultStep;		// Process()終了時の_resultStep


	void	PlaySE(int seNo);	// SEを鳴らす
	int		_resultSECnt;		// SEを鳴らすためのカウンタ（実際にならした数）
	int		_resultSEPlayCnt;	// SEを鳴らすためのカウンタ（PlaySE()を呼び出した回数）

#define		SE_TICK_1	0
#define		SE_TICK_2	1
#define		SE_TOTAL	2
#define		_SE_ALL_	3
	int		_se[_SE_ALL_];				// SE配列
};

