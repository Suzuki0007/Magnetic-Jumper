/*********************************************************************/
//* \file   scenegamemiddlescenario.h
// * \brief  中間シナリオクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/30
 /*********************************************************************/

#pragma once
#include "scenebase.h"
#include "sounditembgm.h"
#include "sounditemoneshot.h"

namespace
{
	static constexpr auto MIDDLE_SCENARIO1_MAX = 3;
	static constexpr auto MIDDLE_SCENARIO2_MAX = 5;
	static constexpr auto MIDDLE_CHAT_WINDOW_FRAME = 16;
	static constexpr auto MIDDLE_OPERATOR_FRAME = 30;
	static constexpr auto MIDDLE_OPERATOR2_FRAME = 30; // 追加：2つ目オペレータのフレーム数
}

class SceneGameMiddleScenario : public SceneBase
{
public:

	explicit SceneGameMiddleScenario(int stageNo);		// コンストラクタ
	virtual ~SceneGameMiddleScenario();					// デストラクタ

	virtual void Input() override;						// 入力
	virtual void Process() override;					// 処理
	virtual void Draw() override;						// 描画

protected:
	int _cgBg[MIDDLE_SCENARIO1_MAX];					// 1ステージから2ステージまでのシナリオ背景画像
	int _cgBg2[MIDDLE_SCENARIO2_MAX];					// 2ステージから3ステージまでのシナリオ背景画像
	int _cgpress;										// プレス画像ID
	SoundItemOneShot* _voice1;							// 1ボイス
	SoundItemOneShot* _voice2;							// 2ボイス
	SoundItemOneShot* _voice3;							// boss前3ボイス
	SoundItemOneShot* _voice4;							// boss前4ボイス

	// 中間シナリオ専用チャットウィンドウ
	int _cgMiddleChatWindow[MIDDLE_CHAT_WINDOW_FRAME];	// チャットウィンドウ画像の読み込み(中間シナリオ用)
	int _middleChatWindowFrame;							// チャットウィンドウの現在フレーム数(中間)
	int _middleChatWindowAnimeCnt;						// チャットウィンドウのアニメーションカウント(中間)
	int _middleChatWindowAnimSpeed;						// チャットウィンドウのアニメーションスピード(中間)
	int _middleChatWindow_x;								// チャットウィンドウのX座標(中間)
	int _middleChatWindow_y;								// チャットウィンドウのY座標(中間)
	// オペレータ1
	int _cgMiddleOperator[MIDDLE_OPERATOR_FRAME];        // 中間シナリオ用オペレータ画像ハンドル
	int _middleOperatorFrame;                            // 現在フレーム
	int _middleOperatorAnimeCnt;                         // アニメーションカウント
	int _middleOperatorAnimSpeed;                        // アニメーション速度
	int _middleOperator_x;                               // 描画X
	int _middleOperator_y;                               // 描画Y
	// オペレータ2（別名の変数と定数）
	int _cgMiddleOperator2[MIDDLE_OPERATOR2_FRAME];    // 2つ目のオペレータ画像ハンドル配列
	int _middleOperator2Frame;                          // 2つ目の現在フレーム
	int _middleOperator2AnimeCnt;                       // 2つ目のアニメカウント
	int _middleOperator2AnimSpeed;                      // 2つ目のアニメ速度
	int _middleOperator2_x;                             // 2つ目のX座標
	int _middleOperator2_y;                             // 2つ目のY座標
};