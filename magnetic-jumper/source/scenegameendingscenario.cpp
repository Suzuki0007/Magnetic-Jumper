/*********************************************************************/
// * \file   scenegameendingscenario.cpp
// * \brief  エンディングシナリオ
// *
// * \author 鈴木裕稀
// * \date   2025/8/2
 /*********************************************************************/

#include "scenegameendingscenario.h"
#include "scenegameclear.h"
#include "gamemain.h"

// コンストラクタ
SceneGameEndingScenario::SceneGameEndingScenario(int stageNo)
{
	_stageno = stageNo;															// ステージ番号を代入

	// 背景初期化
	for(int i = 0; i < ENDING_SCENARIO_MAX; ++i) _cgBgEnding[i] = -1;

	_bgm = new SoundItemBGM("res/bgm/BGM_ED.mp3", "ending");					// BGM
	_voice1 = new SoundItemOneShot("res/voice/nabi/end.wav", "voice1");			// 1ボイス
	_voice2 = new SoundItemOneShot("res/voice/ne-su/PL_ED.wav", "voice2");		// 2ボイス
	_se = new SoundItemSE("res/se/SE_AButton.mp3", "pagebutton");				// SE
	_soundplay = false;															// BGM再生フラグ初期化
	_skip = false;																// スキップフラグ初期化

	// 背景読み込み
	_cgBgEnding[0] = LoadGraph("res/Ending/end-introduction1.png");
	_cgBgEnding[1] = LoadGraph("res/Ending/end-introduction2.png");
	_cgBgEnding[2] = LoadGraph("res/Ending/ED_Story2.png");
	_cgBgEnding[3] = LoadGraph("res/Ending/ED_Story.png");

	// エンディングチャットウィンドウ初期化
	for(int i = 0; i < ENDING_CHAT_WINDOW_FRAME; ++i)
	{
		_cgEndingChatWindow[i] = -1;
	}
	_endingChatWindowFrame = 0;
	_endingChatWindowAnimeCnt = 0;
	_endingChatWindowAnimSpeed = 8;	// 中間シナリオと同じ速度
	_endingChatWindow_x = 125;		// 表示X（必要なら調整）
	_endingChatWindow_y = 730;		// 表示Y（必要なら調整）

	// エンディングチャットウィンドウ画像読み込み
	{
		int tempHandles[ENDING_CHAT_WINDOW_FRAME];
		int ret = LoadDivGraph("res/animation/talkwindow.png", ENDING_CHAT_WINDOW_FRAME, ENDING_CHAT_WINDOW_FRAME, 1, 1670, 280, tempHandles);
		if(ret == 0)
		{
			for(int i = 0; i < ENDING_CHAT_WINDOW_FRAME; ++i)
			{
				_cgEndingChatWindow[i] = tempHandles[i];
			}
		}
	}

	_pageno = 0;
	ColorFadeIn(30);
	_step = 0;
}

// デストラクタ
SceneGameEndingScenario::~SceneGameEndingScenario()
{
	// 背景解放
	for(int i = 0; i < ENDING_SCENARIO_MAX; ++i)
	{
		if(_cgBgEnding[i] != -1) DeleteGraph(_cgBgEnding[i]);
	}

	// エンディングチャットウィンドウ解放
	for(int i = 0; i < ENDING_CHAT_WINDOW_FRAME; ++i)
	{
		if(_cgEndingChatWindow[i] != -1)
		{
			DeleteGraph(_cgEndingChatWindow[i]);
		}
	}

	// voice 削除
	if(_voice1) { _voice1->Stop(); delete _voice1; _voice1 = nullptr; }
	if(_voice2) { _voice2->Stop(); delete _voice2; _voice2 = nullptr; }
}

// 入力
void SceneGameEndingScenario::Input()
{
	// 既存処理（そのまま）
}

// 処理
void SceneGameEndingScenario::Process()
{
	// BGM再生処理（既存）
	if(_bgm && !_soundplay)
	{
		if(gGlobal != nullptr && gGlobal->IsLoadFinish() != 0)
		{
			_bgm->SetVolume(120);
			_bgm->Play();
			_soundplay = true;
		}
	}

	// ページ遷移等の処理（修正版）
	switch(_step)
	{
	case 0:
	{
		// 通常入力待ち
		if(gPad._trg & PAD_INPUT_1)
		{
			// 必要ならボタンSEを鳴らす
			if(_se) _se->Play();

			switch(_pageno)
			{
			case 0:
			{
				// 1 -> 2 (インスタント)
				_pageno++;
				break;
			}
			case 1:
			{
				// 2枚目(index=1) -> 3枚目(index=2)
				// 【ここはフェードアウト→フェードインで移行する】
				ColorFadeOut(0, 0, 0, 60);
				_step = 2; // フェードアウト完了待ち（フェードインで _voice1 を再生）
				break;
			}
			case 2:
			{
				// 3枚目(index=2) -> 4枚目(index=3)
				// ユーザ要望: この遷移はフェード無しで即時遷移する
				// そのためフェードを開始せず即時ページ切替、ボイス切替を行う
				_pageno++; // 直接進める

				// 3->4 への移動時は _voice1 を止めて _voice2 を再生
				if(_voice1) _voice1->Stop();
				if(_voice2) _voice2->Play();

				// _step はそのまま通常状態（0）
				break;
			}
			case 3:
			default:
			{
				// 最終ページでボタンを押したら終了へ移行
				if(_bgm) _bgm->Stop();
				ColorFadeOut(0, 0, 0, 60);
				_step = 1; // 終了フェード完了待ち
				break;
			}
			}
		}

		// スキップ或いはキャンセル（例: PAD_INPUT_3）が押されたら終了
		if(gPad._trg & PAD_INPUT_3)
		{
			if(_bgm) _bgm->Stop();
			ColorFadeOut(0, 0, 0, 60);
			_step = 1;
		}
		break;
	}
	case 1:
	{
		// 終了用フェードアウトの完了チェック -> シーン遷移
		if(IsColorFade() == 0)
		{
			SceneBase* scene = new SceneGameClear();
			ChangeScene(scene);
		}
		break;
	}
	case 2:
	{
		// フェードアウトが完了した -> ページを進めてフェードインへ
		if(IsColorFade() == 0)
		{
			if(_pageno + 1 < ENDING_SCENARIO_MAX)
			{
				_pageno++;
				ColorFadeIn(60);
				_step = 3; // フェードイン完了待ち
			}
			else
			{
				// もし次ページが無ければ終了へ
				if(_bgm) _bgm->Stop();
				ColorFadeOut(0, 0, 0, 60);
				_step = 1;
			}
		}
		break;
	}
	case 3:
	{
		// フェードインが完了したときに、そのページ固有のボイスを再生する
		if(IsColorFade() == 0)
		{
			// フェードイン直後のページ判定
			if(_pageno == 2)
			{
				// 3枚目（index=2）が表示された直後に _voice1 を再生
				if(_voice1) _voice1->Play();
			}
			else if(_pageno == 3)
			{
				// 4枚目（index=3）が表示された直後に _voice1 を停止して _voice2 を再生
				// （ただし 3->4 をフェード無しで遷移した場合は既に再生済みなので二重再生は問題なし）
				if(_voice1) _voice1->Stop();
				if(_voice2) _voice2->Play();
			}

			_step = 0; // 通常状態へ戻る
		}
		break;
	}
	}

	// チャットウィンドウアニメ更新（スキップ時は停止）
	if(!_skip)
	{
		_endingChatWindowAnimeCnt++;
		if(_endingChatWindowAnimeCnt >= _endingChatWindowAnimSpeed)
		{
			_endingChatWindowAnimeCnt = 0;
			_endingChatWindowFrame = (_endingChatWindowFrame + 1) % ENDING_CHAT_WINDOW_FRAME;
		}
	}
}

// 描画
void SceneGameEndingScenario::Draw()
{
	// 安全に描画する（インデックスチェックとハンドルチェック）
	if(_pageno >= 0 && _pageno < ENDING_SCENARIO_MAX && _cgBgEnding[_pageno] != -1)
	{
		DrawGraph(0, 0, _cgBgEnding[_pageno], FALSE);		// 背景描画
	}
}