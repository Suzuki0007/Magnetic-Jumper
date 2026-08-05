/*********************************************************************/
//* \file   scenegamestageclear.h
// * \brief  ステージクリアクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#pragma once
#include "scenebase.h"
#include "sounditemse.h"

class SceneGameStageClear : public SceneBase
{
public:
	explicit SceneGameStageClear(int stageNo);		// コンストラクタ
	virtual ~SceneGameStageClear();					// デストラクタ

	virtual void Input() override;					// 入力
	virtual void Process() override;				// 更新
	virtual void Draw() override;					// 描画

protected:
	int _cgmovie;									// ステージクリア動画
	bool _moviestarted;								// ムービーが再生するかどうか
	bool _movieended;								// ムービー終了したかどうか
	int _moviestopcnt;								// ムービー終了後の待機時間
	int _cgpress;									// スキップボタン画像
	int _skip_x;									// スキップボタンX座標
	int _skip_y;									// スキップボタンY座標
};

