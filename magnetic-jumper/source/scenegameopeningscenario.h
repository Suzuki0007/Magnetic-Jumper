/*********************************************************************/
// * \file   scenegameopscenario.h
// * \brief  オープニングシナリオ
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/
#pragma once
#include "scenebase.h"
#include "sounditemoneshot.h"
#include "sounditembgm.h"


namespace
{
	static constexpr auto SCENARIO_MAX = 11;			// シナリオ枚数
	static constexpr auto SIDE_ANIMETION = 4;			// サイドアニメーションフレーム数
	static constexpr auto CHAT_WINDOW_FRAME = 16;		// チャットウィンドウアニメフレーム数
	static constexpr auto OPERATOR_FRAME = 30;			// オペレータアニメフレーム数
	static constexpr auto OPERATOR2_FRAME = 30;			// 2つ目のオペレータアニメフレーム数
}

class SceneGameOpeningScenario : public SceneBase
{
public:
	explicit SceneGameOpeningScenario();				// コンストラクタ
	virtual ~SceneGameOpeningScenario();				// デストラクタ
	virtual void Input() override;						// 入力処理
	virtual void Process() override;					// 計算処理
	virtual void Draw() override;						// 描画処理

protected:
	int _cgbg[SCENARIO_MAX];							// 背景画像ID
	int _cgsidebg;										// 右端画像ID

	SoundItemOneShot* _scenario4;						// シナリオ4のボイス
	SoundItemOneShot* _scenario5;						// シナリオ5のボイス
	SoundItemOneShot* _scenario6;						// シナリオ6のボイス
	SoundItemOneShot* _scenario7;						// シナリオ7のボイス
	SoundItemOneShot* _scenario9;						// シナリオ9のボイス
	SoundItemOneShot* _scenario10;						// シナリオ10のボイス

	int _cgsideanim[SIDE_ANIMETION];					// サイドアニメーション画像の読み込み
	int _sideanimframe;									// サイドアニメーションの現在フレーム
	int _sideanimcnt;									// サイドアニメーションのカウント
	int _sideanimframespan;								// サイドアニメーションの切替フレーム数
	int _margin;										// 余白

	int _cgchatwindow[CHAT_WINDOW_FRAME];				// チャットウィンドウ画像の読み込み
	int _chatwindowframe;								// チャットウィンドウの現在フレーム数
	int _chatwindowanimecnt;							// チャットウィンドウのアニメーションカウント
	int _chatwindowanimspeed;							// チャットウィンドウのアニメーションスピード
	int _chatwindow_x;									// チャットウィンドウのX座標
	int _chatwindow_y;									// チャットウィンドウのY座標

	int _cgoperator[OPERATOR_FRAME];					// オペレータ1画像の読み込み
	int _operatorframe;									// オペレータ1のフレーム数
	int _operatoranimecnt;								// オペレータ1のアニメーションカウント
	int _operatoranimspeed;								// オペレータ1のアニメーションスピード
	int _operator_x;									// オペレータ1のX座標
	int _operator_y;									// オペレータ1のY座標

	int _cgoperator2[OPERATOR2_FRAME];					// オペレータ2画像の読み込み
	int _operator2frame;								// オペレータ2のフレーム数
	int _operator2animecnt;								// オペレータ2のアニメーションカウント
	int _operator2animspeed;							// オペレータ2のアニメーションスピード
	int _operator2_x;									// オペレータ2のX座標
	int _operator2_y;									// オペレータ2のY座標
};