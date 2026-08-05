/*********************************************************************/
// * \file   scenegameover.cpp
// * \brief  ゲームオーバークラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#include <DxLib.h>
#include "scenegameover.h"
#include "gamepad.h"
#include "gamemain.h"
#include "scenegamemain.h"



// コンストラクタ
SceneGameOver::SceneGameOver(int stageNo)
{
	_stageNo = stageNo; // ステージ番号を保存
	_cgBg = LoadGraph("res/GameOver.png");				// ゲームオーバーの背景画像の読み込み
	_bgm = new SoundItemBGM("res/bgm/GameOver.mp3", "GameOver");
	gSndServer.Add(_bgm);
	_soundPlayed = false;								// BGM再生フラグを立てる
	//_bgm->Play();
}

// デストラクタ
SceneGameOver::~SceneGameOver()
{
	DeleteGraph(_cgBg);		// 背景画像の解放
}

// 入力処理
void SceneGameOver::Input()
{
	//何もしない
}

// 更新処理
void SceneGameOver::Process()
{
	// 非同期読み込み完了を待ってからBGMを再生する（ロード中はBGMを流さない）
	if(_bgm && !_soundPlayed)
	{
		if(gGlobal != nullptr && gGlobal->IsLoadFinish() != 0)
		{
			_bgm->Play();
			_soundPlayed = true;
		}
	}

	if(gPad._trg & PAD_INPUT_1) {
		SceneBase* scene = nullptr; // 変数をスコープの先頭で一度だけ定義
		switch(_stageNo) 
		{
			case 1:
				_bgm->Stop();
				// ステージ1のゲームオーバー
				scene = new SceneGameMain(1);
				break;
			case 2:
				_bgm->Stop();
				// ステージ2のゲームオーバー
				scene = new SceneGameMain(2);
				break;
			case 3:
				_bgm->Stop();
				// ステージ3のゲームオーバー
				scene = new SceneGameMain(3);
				break;
		}
		if(scene != nullptr) {
			ChangeScene(scene); // シーンを変更
		}
	}
}

// 描画処理
void SceneGameOver::Draw()
{
	DrawGraph(0, 0, _cgBg, FALSE); // 背景画像を描画
}