/*********************************************************************/
// * \file   scenegamescenario.cpp
// * \brief  SceneGameScenarioの基底クラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#include "DxLib.h"
#include "gamepad.h"
#include "gamemain.h"
#include "scenegamescenario.h"
#include "scenegamemain.h"

// コンストラクタ
SceneGameScenario::SceneGameScenario()
{
	_cgBg[0] = LoadGraph("res/scenario1.png");		// シナリオ1の背景画像の読み込み
	_cgBg[1] = LoadGraph("res/scenario2.png");		// シナリオ2の背景画像の読み込み
	_cgBg[2] = LoadGraph("res/scenario3.png");		// シナリオ3の背景画像の読み込み
	_cgBg[3] = LoadGraph("res/scenario4.png");		// シナリオ4の背景画像の読み込み
	_cgBg[4] = LoadGraph("res/scenario5.png");		// シナリオ5の背景画像の読み込み
	_cgBg[5] = LoadGraph("res/scenario6.png");		// シナリオ6の背景画像の読み込み
	_cgBg[6] = LoadGraph("res/scenario7.png");		// シナリオ7の背景画像の読み込み
	_cgBg[7] = LoadGraph("res/scenario8.png");		// シナリオ8の背景画像の読み込み
	_cgBg[8] = LoadGraph("res/scenario9.png");		// シナリオ9の背景画像の読み込み
	_cgBg[9] = LoadGraph("res/scenario10.png");		// シナリオ10の背景画像の読み込み
	_cgBg[10] = LoadGraph("res/scenario11.png");	// シナリオ11の背景画像の読み込み
	_cgBg[11] = LoadGraph("res/scenario12.png");	// シナリオ12の背景画像の読み込み
	_cgBg[12] = LoadGraph("res/scenario13.png");	// シナリオ13の背景画像の読み込み
	_cgBg[13] = LoadGraph("res/scenario14.png");	// シナリオ14の背景画像の読み込み
	_cgBg[14] = LoadGraph("res/scenario15.png");	// シナリオ15の背景画像の読み込み
	_cgBg[15] = LoadGraph("res/scenario16.png");	// シナリオ16の背景画像の読み込み
	_cgBg[16] = LoadGraph("res/scenario17.png");	// シナリオ17の背景画像の読み込み
	_cgBg[17] = LoadGraph("res/scenario18.png");	// シナリオ18の背景画像の読み込み
	_cgBg[18] = LoadGraph("res/scenario19.png");	// シナリオ19の背景画像の読み込み
	_cgBg[19] = LoadGraph("res/scenario20.png");	// シナリオ20の背景画像の読み込み

	_pageNo = 0; // 現在のページ番号を初期化

	_SHandle = LoadSoundMem("res/scenario_bgm.mp3");	// BGMの読み込み
	PlaySoundMem(_SHandle, DX_PLAYTYPE_LOOP);			// シナリオBGMの再生
}

// デストラクタ
SceneGameScenario::~SceneGameScenario()
{
	for (int i = 0; i < SCENARIO_MAX; i++)
	{
		if(_cgBg[i] != -1)			// 画像が読み込まれている場合のみ
		{

			DeleteGraph(_cgBg[i]); // 背景画像の解放
		}
	}
	StopSoundMem(_SHandle);		// BGMの停止
	DeleteSoundMem(_SHandle);	// BGMの解放
}

// 入力処理
void SceneGameScenario::Input()
{
	// 何もしない
}

// 更新処理
void SceneGameScenario::Process()
{
	int padNo = 0; // ゲームパッドの番号
	if (gPad._m[padNo]._trg & PAD_INPUT_2) // ゲームパッドの2番ボタンが押されたら
	{
		if (_pageNo < SCENARIO_MAX) // 最大ページ数を超えたら
		{
			_pageNo++; // ページ番号を進める
		}
		else
		{
			SceneBase* scene = new SceneGameMain(1); // タイトルシーンを生成
			ChangeScene(scene); // シーンを変更
		}
	}
}

// 描画処理
void SceneGameScenario::Draw()
{
	//if(_pageNo < 0 || _pageNo >= SCENARIO_MAX)
	//{
	//	printf("Error: _pageNo is out of range. _pageNo = %d\n", _pageNo);
	//	return;
	//}

	//if(_cgBg[_pageNo] == -1)
	//{
	//	printf("Error: _cgStory[%d] is not loaded properly.\n", _pageNo);
	//	return;
	//}

	//DrawGraph(0, 0, _cgBg[_pageNo], FALSE); // 背景画像を描画
	DrawFormatString(600, 650, GetColor(255, 255, 0), "ページ %d / %d", _pageNo + 1, SCENARIO_MAX); // 黄色で中央下部に表示
}