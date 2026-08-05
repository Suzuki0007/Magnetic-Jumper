/*********************************************************************/
// * \file   sceneint.h
// * \brief  ロゴクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#pragma once
#include "scenebase.h"
#include "sounditemoneshot.h"

class SceneInit : public SceneBase
{
public:

	explicit SceneInit();				// コンストラクタ
	virtual ~SceneInit();				// デストラクタ

	virtual void Input() override;		// 入力
	virtual void Process() override;	// 処理
	virtual void Draw() override;		// 描画

protected:
	int _cgbg;							//背景画像
	int _step;							//初期化ステップ
	int _stepcnt;						//初期化ステップカウント

	int _voicechoice;					//ボイス選択

	SoundItemOneShot* _oneshot2;		// ボイス
};

