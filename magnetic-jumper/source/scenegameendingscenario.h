/*********************************************************************/
// * \file   scenegameendingscenario.h
// * \brief  エンディングシナリオ
// *
// * \author 鈴木裕稀
// * \date   2025/8/2
 /*********************************************************************/

#pragma once
#include "scenebase.h"
#include "sounditembgm.h"
#include "sounditemoneshot.h"

static constexpr auto ENDING_SCENARIO_MAX = 4;			// エンディングシナリオの最大数
static constexpr auto ENDING_CHAT_WINDOW_FRAME = 16;	// チャットウィンドウアニメフレーム数（エンディング用）

class SceneGameEndingScenario : public SceneBase
{
public:
	explicit SceneGameEndingScenario(int stageNo);		// コンストラクタ
	virtual ~SceneGameEndingScenario();					// デストラクタ
	void Input() override;								// 入力
	void Process() override;							// 処理
	void Draw() override;								// 描画

protected:
	int _cgBgEnding[ENDING_SCENARIO_MAX];				// 背景画像ID（エンディング）
	SoundItemOneShot* _voice1;							// 1ボイス
	SoundItemOneShot* _voice2;							// 2ボイス

	// エンディング専用チャットウィンドウ
	int _cgEndingChatWindow[ENDING_CHAT_WINDOW_FRAME];	// チャットウィンドウ画像の読み込み(エンディング用)
	int _endingChatWindowFrame;							// チャットウィンドウの現在フレーム数(エンディング)
	int _endingChatWindowAnimeCnt;						// チャットウィンドウのアニメーションカウント(エンディング)
	int _endingChatWindowAnimSpeed;						// チャットウィンドウのアニメーションスピード(エンディング)
	int _endingChatWindow_x;								// チャットウィンドウのX座標(エンディング)
	int _endingChatWindow_y;								// チャットウィンドウのY座標(エンディング)
};