/*********************************************************************/
//* \file   scenegameover.h
// * \brief  ゲームオーバークラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#pragma once
#include "scenebase.h"
#include "sounditembgm.h"

class SceneGameOver : public SceneBase
{
public:
	SceneGameOver(int stageNo);				// コンストラクタ
	virtual ~SceneGameOver();		// デストラクタ

	virtual void Input() override;		// 入力処理
	virtual void Process() override;	// 更新処理
	virtual void Draw() override;		// 描画処理
protected:
	int _cgBg;				// 背景画像のID
};

