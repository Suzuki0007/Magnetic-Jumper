/*********************************************************************/
//* \file   scenegameclear.h
// * \brief  ゲームクリアクラス
// *
// * \author 鈴木裕稀
// * \date   2025/9/18
 /*********************************************************************/

#pragma once
#include "scenebase.h"
#include "sounditembgm.h"

namespace
{
	static const int GAME_CLEAR_MAX = 1;	// ゲームクリアの最大数
}

class SceneGameClear : public SceneBase
{
public:
	SceneGameClear();						// コンストラクタ
	virtual ~SceneGameClear();				// デストラクタ

	virtual void Input() override;			// 入力処理
	virtual void Process() override;		// 計算処理
	virtual void Draw() override;			// 描画処理

protected:
	int _endmovie;							// エンドロール動画
};