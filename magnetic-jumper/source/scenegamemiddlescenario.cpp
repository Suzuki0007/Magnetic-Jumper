/*********************************************************************/
// * \file   scenegamemiddlescenario.cpp
// * \brief  中間シナリオクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/30
 /*********************************************************************/

#include "scenegamemiddlescenario.h"
#include "gamemain.h"
#include "scenegamemain.h"
#include "gamepad.h"
#include "DxLib.h"

// コンストラクタ
SceneGameMiddleScenario::SceneGameMiddleScenario(int stageNo)
{
	_stageno = stageNo;																		// ステージ番号を保存
	_skip = false;																			// シナリオをスキップフラグ
	_soundplay = false;																		// BGM再生フラグを立てる
	_cgBg[0] = -1;																			// シナリオ1の背景画像の初期化
	_cgBg[1] = -1;																			// シナリオ2の背景画像の初期化
	_cgBg[2] = -1;																			// シナリオ3の背景画像の初期化
	_cgBg2[0] = -1;																			// シナリオ1の背景画像の初期化
	_cgBg2[1] = -1;																			// シナリオ2の背景画像の初期化
	_cgBg2[2] = -1;																			// シナリオ3の背景画像の初期化
	_cgBg2[3] = -1;																			// シナリオ4の背景画像の初期化
	_cgBg2[4] = -1;																			// シナリオ5の背景画像の初期化
	_voice1 = nullptr;																		// 1ボイスの初期化
	_voice2 = nullptr;																		// 2ボイスの初期化
	_voice3 = nullptr;																		// boss前3ボイスの初期化
	_voice4 = nullptr;																		// boss前4ボイスの初期化

	// ステージ毎の画像初期化
	switch(_stageno)
	{
	case 1:
	{
		_cgBg[0] = LoadGraph("res/Middle/Stage_Story1.png");							// シナリオ1の背景画像の読み込み
		_cgBg[1] = LoadGraph("res/Middle/Stage_Story2.png");							// シナリオ2の背景画像の読み込み
		_cgBg[2] = LoadGraph("res/MisshioStart.png");									// シナリオ3の背景画像の読み込み
		_cgpress = LoadGraph("res/Pres_A.png");										// プレス画像の読み込み
		_bgm = new SoundItemBGM("res/bgm/maou_bgm_cyber22.mp3", "opening");			// BGM
		_oneshot = new SoundItemOneShot("res/voice/MissionSart.wav", "start");			// ミッションスタートボイス
		_voice1 = new SoundItemOneShot("res/voice/nabi/yarimasita.wav", "voice1");		// 1ボイス
		_voice2 = new SoundItemOneShot("res/voice/ne-su/PL_go.wav", "voice2");			// 2ボイス
		_se = new SoundItemSE("res/se/SE_AButton.mp3", "pagebutton");				// SEボタン
		break;
	}
	case 2:
	{
		_cgBg2[0] = LoadGraph("res/Middle/BossStory1.png");								// シナリオ1の背景画像の読み込み
		_cgBg2[1] = LoadGraph("res/Middle/BossStory2.png");								// シナリオ2の背景画像の読み込み
		_cgBg2[2] = LoadGraph("res/Middle/BossStory3.png");								// シナリオ3の背景画像の読み込み
		_cgBg2[3] = LoadGraph("res/Middle/BossStory4.png");								// シナリオ4の背景画像の読み込み
		_cgBg2[4] = LoadGraph("res/MisshioStart.png");									// ミッションスタートの背景画像の読み込み
		_cgpress = LoadGraph("res/Pres_A.png");										// プレス画像の読み込み
		_bgm = new SoundItemBGM("res/bgm/maou_bgm_cyber22.mp3", "opening");			// BGM
		_oneshot = new SoundItemOneShot("res/voice/MissionSart.wav", "start");			// ミッションスタートボイス
		_voice2 = new SoundItemOneShot("res/voice/nabi/arega.wav", "voice2");			// 2ボイス
		_voice3 = new SoundItemOneShot("res/voice/boss/BOSS_haijyo.wav", "voice3");	// boss前3ボイス
		_voice4 = new SoundItemOneShot("res/voice/ne-su/PL_Battle.wav", "voice4");		// boss前4ボイス
		_se = new SoundItemSE("res/se/SE_AButton.mp3", "pagebutton");				// SEボタン
		break;
	}
	}

	// --- 中間シナリオ用チャットウィンドウ初期化 ---
	for(int i = 0; i < MIDDLE_CHAT_WINDOW_FRAME; ++i)
	{
		_cgMiddleChatWindow[i] = -1;						// 画像の初期化
	}
	_middleChatWindowFrame = 0;
	_middleChatWindowAnimeCnt = 0;
	_middleChatWindowAnimSpeed = 8;
	_middleChatWindow_x = 125;
	_middleChatWindow_y = 730;

	{
		int tempHandles[MIDDLE_CHAT_WINDOW_FRAME];
		int ret = LoadDivGraph("res/animation/talkwindow.png", MIDDLE_CHAT_WINDOW_FRAME, MIDDLE_CHAT_WINDOW_FRAME, 1, 1670, 280, tempHandles);
		if(ret == 0)
		{
			for(int i = 0; i < MIDDLE_CHAT_WINDOW_FRAME; ++i)
			{
				_cgMiddleChatWindow[i] = tempHandles[i];
			}
		}
	}

	// --- オペレータ1 初期化 ---
	for(int i = 0; i < MIDDLE_OPERATOR_FRAME; ++i)
	{
		_cgMiddleOperator[i] = -1;
	}
	_middleOperatorFrame = 0;
	_middleOperatorAnimeCnt = 0;
	_middleOperatorAnimSpeed = 4;
	_middleOperator_x = 1100;
	_middleOperator_y = 130;

	{
		int tempHandles1[MIDDLE_OPERATOR_FRAME];
		int ret1 = LoadDivGraph("res/animation/naviwindow1.png", MIDDLE_OPERATOR_FRAME, MIDDLE_OPERATOR_FRAME, 1, 485, 530, tempHandles1);
		if(ret1 == 0)
		{
			for(int i = 0; i < MIDDLE_OPERATOR_FRAME; ++i)
			{
				_cgMiddleOperator[i] = tempHandles1[i];
			}
		}
	}

	// --- オペレータ2 初期化 ---
	for(int i = 0; i < MIDDLE_OPERATOR2_FRAME; ++i)
	{
		_cgMiddleOperator2[i] = -1;
	}
	_middleOperator2Frame = 0;
	_middleOperator2AnimeCnt = 0;
	_middleOperator2AnimSpeed = 5;
	_middleOperator2_x = 1100;
	_middleOperator2_y = 130;

	{
		int tempHandles2[MIDDLE_OPERATOR2_FRAME];
		int ret2 = LoadDivGraph("res/animation/naviwindow2.png", MIDDLE_OPERATOR2_FRAME, MIDDLE_OPERATOR2_FRAME, 1, 485, 530, tempHandles2);
		if(ret2 == 0)
		{
			for(int i = 0; i < MIDDLE_OPERATOR2_FRAME; ++i)
			{
				_cgMiddleOperator2[i] = tempHandles2[i];
			}
		}
	}

	_pageno = 0;																			// 現在のページ番号を初期化
	ColorFadeIn(30);																		// 30フレームでフェードイン
}

// デストラクタ
SceneGameMiddleScenario::~SceneGameMiddleScenario()
{
	//画像の解放
	//シナリオ1画像
	for(int i = 0; i < MIDDLE_SCENARIO1_MAX; i++)
	{
		if(_cgBg[i] != -1)					// 画像が読み込まれている場合のみ
		{
			DeleteGraph(_cgBg[i]);			// 背景画像の解放
		}
	}

	//シナリオ2画像
	for(int i = 0; i < MIDDLE_SCENARIO2_MAX; i++)
	{
		if(_cgBg[i] != -1)					// 画像が読み込まれている場合のみ
		{
			DeleteGraph(_cgBg[i]);			// 背景画像の解放
		}
	}

	for(int i = 0; i < MIDDLE_CHAT_WINDOW_FRAME; ++i)
	{
		if(_cgMiddleChatWindow[i] != -1)
		{
			DeleteGraph(_cgMiddleChatWindow[i]);
		}
	}
	// オペレータ1画像の解放
	for(int i = 0; i < MIDDLE_OPERATOR_FRAME; ++i)
	{
		if(_cgMiddleOperator[i] != -1)
		{
			DeleteGraph(_cgMiddleOperator[i]);
		}
	}
	// オペレータ2画像の解放
	for(int i = 0; i < MIDDLE_OPERATOR2_FRAME; ++i)
	{
		if(_cgMiddleOperator2[i] != -1)
		{
			DeleteGraph(_cgMiddleOperator2[i]);
		}
	}
	// voice1の解放
	if(_voice1)								// ボイスが存在する場合
	{
		delete _voice1;						// メモリ解放
		_voice1 = nullptr;					// ポインタをnullptrに設定
	}
	// voice2の解放
	if(_voice2)								// ボイスが存在する場合
	{
		delete _voice2;						// メモリ解放
		_voice2 = nullptr;					// ポインタをnullptrに設定
	}
	// voice3の解放
	if(_voice3)								// ボイスが存在する場合
	{
		delete _voice3;						// メモリ解放
		_voice3 = nullptr;					// ポインタをnullptrに設定
	}
	// voice4の解放
	if(_voice4)								// ボイスが存在する場合
	{
		delete _voice4;						// メモリ解放
		_voice4 = nullptr;					// ポインタをnullptrに設定
	}
}

// 入力
void SceneGameMiddleScenario::Input()
{
	// 何もしない
}

// 処理
void SceneGameMiddleScenario::Process()
{
	// 非同期読み込み完了を待ってからBGMを再生する（ロード中はBGMを流さない）
	if(_bgm && !_soundplay)												// BGMが存在していて、まだ再生されていない場合
	{
		// グローバル変数が存在していて、読み込みが完了している場合
		if(gGlobal != nullptr && gGlobal->IsLoadFinish() != 0)			// 読み込みが完了している場合
		{
			_bgm->SetVolume(100);										// BGMの音量を設定
			_soundplay = true;											// BGM再生フラグを立てる
			_bgm->Play();												// BGMを再生
			// 1ボイスを再生
			if(_voice1 != nullptr)										// 1ボイスが存在している場合
			{
				_voice1->Play();										// 1ボイスを再生
			}
		}
	}

	// スキップ処理
	if(_skip)															//スキップフラグが立っている場合
	{
		// スキップしてから1フレーム待つ
		if(gPad._trg & PAD_INPUT_1)										// 1ボタンが押されたら
		{
			// 待ちが終わったらシーン遷移
			switch(_stageno)
			{
			case 1:
			{
				SceneBase* scene = new SceneGameMain(2);			// 2ステージ目へ
				ChangeScene(scene);									// シーンを変更
				break;
			}
			case 2:
			{
				SceneBase* scene = new SceneGameMain(3);			// 3ステージ目へ
				ChangeScene(scene);									// シーンを変更
				break;
			}
			}
		}
	}

	// ステージ毎のページ進行処理
	switch(_stageno)
	{
	case 1:
	{
		// 1ボタンでページ進行
		if(gPad._trg & PAD_INPUT_1)										// ゲームパッドの1番ボタンが押されたら
		{
			// ページ番号に応じた処理
			switch(_pageno)
			{
			case 0:
			{
				_se->Play();										// ページ送りSE再生
				// 1ボイスを停止
				if(_voice1)										// 1ボイスが存在している場合
				{
					_voice1->Stop();								// 1ボイスを停止
				}
				// 2ボイスを再生
				if(_voice2)										// 2ボイスが存在している場合
				{
					_voice2->Play();								// 2ボイスを再生
				}
				_pageno++;											// ページ番号を進める
				break;
			}
			case 1:
			{
				_se->Stop();										// ページ送りSE停止
				_se->Play();										// ページ送りSE再生
				// 2ボイスを再生
				if(_voice2)											// 2ボイスが存在している場合
				{
					_voice2->Stop();								// 2ボイスを停止
				}
				// BGMを停止
				if(_bgm)											// BGMが存在している場合
				{
					_bgm->Stop();									// BGMを停止
				}
				_pageno++;											// ページ番号を進める
				break;
			}
			case 2:
			{
				_se->Stop();										// ページ送りSE停止
				_pageno++;											// ページ番号を進める
				 //ミッション開始音を鳴らす
				if(_oneshot)										// ミッションスタートのボイスが存在している場合
				{
					_oneshot->Play();								// ミッションスタートのボイスを再生
				}

				SceneBase* scene = new SceneGameMain(2);			// 2ステージ目へ
				ChangeScene(scene);									// シーンを変更
				break;
			}
			}
		}

		// 3ボタンはスキップする
		if(gPad._trg & PAD_INPUT_3)										// ゲームパッドの3番ボタンが押されたら
		{
			// スキップフラグが立っていなければスキップ処理を行う
			if(!_skip)													// スキップフラグが立っていなければ
			{
				_skip = true;											// スキップフラグを立てる
				_pageno = 2;											// 最後の画像（MissionStart）を表示する
				// 停止すべき音声/音楽を止める
				if(_voice1)												// 1ボイスが存在している場合
				{
					_voice1->Stop();									// 1ボイスを停止
				}
				// 2ボイスを停止
				if(_voice2)												// 2ボイスが存在している場合
				{
					_voice2->Stop();									// 2ボイスを停止
				}
				// BGMを停止
				if(_bgm)												// BGMが存在している場合
				{
					_bgm->Stop();										// BGMを停止
				}
				return;
			}
		}
		break;
	}
	case 2:
	{
		// 1ボタンでページ進行
		if(gPad._trg & PAD_INPUT_1)										// ゲームパッドの1番ボタンが押されたら
		{
			// ページ番号に応じた処理
			switch(_pageno)
			{
			case 0:
			{
				_se->Play();										// ページ送りSE再生
				// 2ボイスを再生
				if(_voice2)											// 2ボイスが存在している場合
				{
					_voice2->Play();								// 2ボイスを再生
				}
				_pageno++;											// ページ番号を進める
				break;
			}
			case 1:
			{
				_se->Stop();										// ページ送りSE停止
				_se->Play();										// ページ送りSE再生
				_voice2->Stop();									// 2ボイスを停止
				_voice3->Play();									// boss前3ボイスを再生
				_pageno++;											// ページ番号を進める
				break;
			}
			case 2:
			{
				_se->Stop();										// ページ送りSE停止
				_se->Play();										// ページ送りSE再生
				_voice3->Stop();									// boss前3ボイスを停止
				_voice4->Play();									// boss前4ボイスを再生
				_pageno++;
				break;
			}
			case 3:
			{
				_se->Stop();										// ページ送りSE停止
				_voice4->Stop();									// boss前4ボイスを停止
				_bgm->Stop();										// BGMを停止
				_pageno++;											// ページ番号を進める
				break;
			}
			case 4:
			{
				_pageno++;											// ページ番号を進める
				// ミッション開始音を鳴らす
				if(_oneshot)										// ミッションスタートのボイスが存在している場合
				{
					_oneshot->Play();								// ミッションスタートのボイスを再生
				}

				SceneBase* scene = new SceneGameMain(3);			// 3ステージ目へ
				ChangeScene(scene);									// シーンを変更
				break;
			}
			}
		}

		// 3ボタンはスキップする
		if(gPad._trg & PAD_INPUT_3)										// ゲームパッドの3番ボタンが押されたら
		{
			// スキップフラグが立っていなければスキップ処理を行う
			if(!_skip)													// スキップフラグが立っていなければ
			{
				_skip = true;											// スキップフラグを立てる
				_pageno = 4;											// 最後の画像（MissionStart）を表示する
				_voice2->Stop();										// 2ボイスを停止
				_voice3->Stop();										// boss前3ボイスを停止
				_voice4->Stop();										// boss前4ボイスを停止
				_bgm->Stop();											// BGMを停止
				_se->Stop();											// ページ送りSE停止
				return;
			}
		}
		break;
	}
	}

	if(!_skip)															// スキップしていない場合
	{
		// チャットウィンドウアニメーションを更新する
		_middleChatWindowAnimeCnt++;
		if(_middleChatWindowAnimeCnt >= _middleChatWindowAnimSpeed)
		{
			_middleChatWindowAnimeCnt = 0;
			_middleChatWindowFrame = (_middleChatWindowFrame + 1) % MIDDLE_CHAT_WINDOW_FRAME;
		}

		// オペレータ1アニメーション更新
		_middleOperatorAnimeCnt++;
		if(_middleOperatorAnimeCnt >= _middleOperatorAnimSpeed)
		{
			_middleOperatorAnimeCnt = 0;
			_middleOperatorFrame = (_middleOperatorFrame + 1) % MIDDLE_OPERATOR_FRAME;
		}

		// オペレータ2アニメーション更新
		_middleOperator2AnimeCnt++;
		if(_middleOperator2AnimeCnt >= _middleOperator2AnimSpeed)
		{
			_middleOperator2AnimeCnt = 0;
			_middleOperator2Frame = (_middleOperator2Frame + 1) % MIDDLE_OPERATOR2_FRAME;
		}
	}
}

// 描画処理
void SceneGameMiddleScenario::Draw()
{
	// ステージ毎の背景画像描画
	switch(_stageno)
	{
	case 1:
	{
		// スキップ時は常に MissionStart + Press を描画
		if(_skip)
		{
			DrawGraph(0, 0, _cgBg[2], FALSE);	// MissionStart画像
			DrawGraph(651, 770, _cgpress, TRUE);	// プレス画像（透過あり）
		}
		else
		{
			DrawGraph(0, 0, _cgBg[_pageno], FALSE); // 背景画像
			// 最終ページならプレス画像を重ねて描画
			if(_pageno == MIDDLE_SCENARIO1_MAX - 1 && _cgpress != -1)
			{
				DrawGraph(651, 770, _cgpress, TRUE);
			}
		}
		break;
	}
	case 2:
	{
		// スキップ時は常に MissionStart + Press を描画
		if(_skip)
		{
			DrawGraph(0, 0, _cgBg2[4], FALSE); // MissionStart画像
			DrawGraph(651, 770, _cgpress, TRUE); // プレス画像（透過あり）
		}
		else
		{
			DrawGraph(0, 0, _cgBg2[_pageno], FALSE); // 背景画像
			if(_pageno == MIDDLE_SCENARIO2_MAX - 1 && _cgpress != -1)
			{
				DrawGraph(651, 770, _cgpress, TRUE);
			}
		}
		break;
	}
	}

	bool isLastScenario = false;
	if(_stageno == 1)
	{
		isLastScenario = (_pageno == MIDDLE_SCENARIO1_MAX - 1);
	}
	else if(_stageno == 2)
	{
		isLastScenario = (_pageno == MIDDLE_SCENARIO2_MAX - 1);
	}

	if(!_skip && !isLastScenario)
	{
		int handle = _cgMiddleChatWindow[_middleChatWindowFrame];
		if(handle != -1)
		{
			DrawGraph(_middleChatWindow_x, _middleChatWindow_y, handle, TRUE);
		}
	}

	// オペレータ1:
	// _stageno == 1 のとき、シナリオ2つ目（_pageno == 1）のときだけ描画
	if(!_skip && _stageno == 1 && _pageno == 1)
	{
		int opHandle = _cgMiddleOperator[_middleOperatorFrame];
		if(opHandle != -1)
		{
			DrawGraph(_middleOperator_x, _middleOperator_y, opHandle, TRUE);
		}
	}

	// オペレータ2:
	// _stageno == 1 または 2 の「シナリオ1（_pageno == 0）」から描画
	if(!_skip && ((_stageno == 1 && _pageno == 0) || (_stageno == 2 && _pageno == 1)))
	{
		int op2Handle = _cgMiddleOperator2[_middleOperator2Frame];
		if(op2Handle != -1)
		{
			DrawGraph(_middleOperator2_x, _middleOperator2_y, op2Handle, TRUE);
		}
	}
}