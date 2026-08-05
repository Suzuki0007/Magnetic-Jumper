/*********************************************************************/
//* \file   scenegamescenario.h
// * \brief  SceneGameScenarioのクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/
#pragma once
#include "scenebase.h"

class SceneGameScenario : public SceneBase
{
public:

	static const int SCENARIO_MAX = 20;	// シナリオの最大数

	SceneGameScenario();				// コンストラクタ
	virtual ~SceneGameScenario();		// デストラクタ

	virtual void Input() override;		// 入力処理
	virtual void Process() override;	// 更新処理
	virtual void Draw() override;		// 描画処理

protected:
	int _cgBg[SCENARIO_MAX];	// 背景画像のID
	int _pageNo;				// 現在のページ番号
	int _SHandle;				// シーンハンドル
};

