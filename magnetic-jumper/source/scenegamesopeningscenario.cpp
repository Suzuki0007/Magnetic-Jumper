/*********************************************************************/
// * \file   scenegameopeningscenario.cpp
// * \brief  オープニングシナリオクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/29
 /*********************************************************************/

#include "gamemain.h"
#include "scenegameopeningscenario.h"
#include "scenegamemain.h"

// コンストラクタ
SceneGameOpeningScenario::SceneGameOpeningScenario()
{
	_cgbg[0] = LoadGraph("res/Opening/OpStory1.png");												// シナリオ1の背景画像の読み込み
	_cgbg[1] = LoadGraph("res/Opening/OpStory2.png");												// シナリオ2の背景画像の読み込み
	_cgbg[2] = LoadGraph("res/Opening/OpStory3.png");												// シナリオ3の背景画像の読み込み
	_cgbg[3] = LoadGraph("res/Opening/OpStory4.png");												// シナリオ4の背景画像の読み込み
	_cgbg[4] = LoadGraph("res/Opening/OpStory5.png");												// シナリオ5の背景画像の読み込み
	_cgbg[5] = LoadGraph("res/Opening/OpStory6.png");												// シナリオ6の背景画像の読み込み
	_cgbg[6] = LoadGraph("res/Opening/OpStory7.png");												// シナリオ7の背景画像の読み込み
	_cgbg[7] = LoadGraph("res/Opening/OpStory8.png");												// シナリオ8の背景画像の読み込み
	_cgbg[8] = LoadGraph("res/Opening/OpStory9.png");												// シナリオ9の背景画像の読み込み
	_cgbg[9] = LoadGraph("res/Opening/OpStory10.png");												// シナリオ10の背景画像の読み込み
	_cgbg[10] = LoadGraph("res/MisshioStart.png");													// シナリオ21の背景画像の読み込み

	_cgsidebg = LoadGraph("res/Pres_A.png");														// 右端画像の読み込み

	_pageno = 0;																					// 現在のページ番号を初期化
	_step = 0;																						// 初期化ステップの初期化
	_skip = false;																					// シナリオスキップフラグを初期化

	_scenario4 = new SoundItemOneShot("res/voice/ne-su/PL_Story1.wav", "scenario4");				// シナリオ4ボイス
	_scenario5 = new SoundItemOneShot("res/voice/nabi/briefing.wav", "scenario5");					// シナリオ5ボイス
	_scenario6 = new SoundItemOneShot("res/voice/ne-su/PL_talk1.wav", "scenario6");				// シナリオ6ボイス
	_scenario7 = new SoundItemOneShot("res/voice/nabi/hai.wav", "scenario7");						// シナリオ7ボイス
	_scenario9 = new SoundItemOneShot("res/voice/nabi/uewo.wav", "scenario9");						// シナリオ9ボイス
	_scenario10 = new SoundItemOneShot("res/voice/ne-su/PL_Battle.wav", "scenario10");				// シナリオ10ボイス
	_oneshot = new SoundItemOneShot("res/voice/MissionSart.wav", "start");						// ミッションスタートボイス
	_bgm = new SoundItemBGM("res/bgm/maou_bgm_cyber22.mp3", "opening");						// BGM
	_se = new SoundItemSE("res/se/SE_AButton.mp3", "pagebutton");							// SEボタン
	_soundplay = false;																				// BGM再生フラグを立てる

	// 右端アニメーションの初期化
	for (int i = 0; i < SIDE_ANIMETION; i++)
	{
		_cgsideanim[i] = -1;																		// 画像の初期化
	}

	_cgsideanim[0] = LoadGraph("res/animation/next.png");											// サイドアニメーション1の画像読み込み
	_cgsideanim[1] = LoadGraph("res/animation/next2.png");											// サイドアニメーション2の画像読み込み
	_cgsideanim[2] = LoadGraph("res/animation/next3.png");											// サイドアニメーション3の画像読み込み
	_cgsideanim[3] = LoadGraph("res/animation/next4.png");											// サイドアニメーション4の画像読み込み
	_sideanimframe = 0;																				// 現在のフレーム数
	_sideanimcnt = 0;																				// アニメーションカウント
	_sideanimframespan = 10;																		// 10フレームの毎に切替
	_margin = 80;																					// 右端アニメの余白

	// チャットウィンドウ用配列初期化
	for (int i = 0; i < CHAT_WINDOW_FRAME; ++i)
	{
		_cgchatwindow[i] = -1;																		// チャットウィンドウ画像の初期化
	}
	_chatwindowframe = 0;																			// チャットウィンドウのフレーム数
	_chatwindowanimecnt = 0;																		// チャットウィンドウのアニメーションカウント
	_chatwindowanimspeed = 8;																		// チャットウィンドウのアニメーションスピード
	_chatwindow_x = 125;																			// チャットウィンドウのX座標
	_chatwindow_y = 730;																			// チャットウィンドウのY座標

	int tempHandles[CHAT_WINDOW_FRAME];																// 一時的にウィンドウ画像を置く
	int ret = LoadDivGraph("res/animation/talkwindow.png", 16, 16, 1, 1670, 280, tempHandles);		// チャットウィンドウ画像の読み込み
	// 成功したら画像を読み込む
	if (ret == 0)																					// 成功したら
	{
		// チャットウィンドウの各フレームを格納する
		for (int i = 0; i < CHAT_WINDOW_FRAME; ++i)
		{
			_cgchatwindow[i] = tempHandles[i];														// チャットウィンドウ画像を格納
		}
	}

	// オペレータ用配列初期化
	for (int i = 0; i < OPERATOR_FRAME; ++i)
	{
		_cgoperator[i] = -1;																		// オペレータ画像の初期化
	}
	_operatorframe = 0;																				// オペレータのフレーム数
	_operatoranimecnt = 0;																			// オペレータのアニメーションカウント
	_operatoranimspeed = 4;																			// オペレータのアニメーションスピード
	_operator_x = 1100;																				// オペレータのX座標
	_operator_y = 130; 																				// オペレータのY座標

	int tempHandles1[OPERATOR_FRAME];																// 一時的にオペレータ画像を置く
	int ret1 = LoadDivGraph("res/animation/naviwindow1.png", 30, 30, 1, 485, 530, tempHandles1);	// オペレータ画像の読み込み
	// 成功したら画像を読み込む
	if (ret1 == 0)																					// 成功したら
	{
		// オペレータの各フレームを格納する
		for (int i = 0; i < OPERATOR_FRAME; ++i)
		{
			_cgoperator[i] = tempHandles1[i];														// オペレータ画像を格納
		}
	}

	// オペレータ2画像の初期化
	for (int i = 0; i < OPERATOR2_FRAME; ++i)
	{
		_cgoperator2[i] = -1;																		// オペレータ2画像の初期化
	}
	_operator2frame = 0;																			// オペレータ2のフレーム数
	_operator2animecnt = 0;																			// オペレータ2のアニメーションカウント
	_operator2animspeed = 5;																		// オペレータ2のアニメーションスピード
	_operator2_x = 1100;		 																		// オペレータ2のX座標
	_operator2_y = 130;																				// オペレータ2のY座標

	int tempHandles2[OPERATOR2_FRAME];																// 一時的にオペレータ2画像を置く
	int ret2 = LoadDivGraph("res/animation/naviwindow2.png", 30, 30, 1, 485, 530, tempHandles2);	// オペレータ2画像の読み込み
	// 成功したら画像を読み込む
	if (ret2 == 0)																					// 成功したら
	{
		// オペレータ2の各フレームを格納する
		for (int i = 0; i < OPERATOR2_FRAME; ++i)
		{
			_cgoperator2[i] = tempHandles2[i];														// オペレータ2画像を格納
		}
	}

	ColorFadeIn(20);																				// 20フレームでフェードイン
}

// デストラクタ
SceneGameOpeningScenario::~SceneGameOpeningScenario()
{
	// シナリオ画像の解放
	for (int i = 0; i < SCENARIO_MAX; i++)
	{
		// 画像が読み込まれている場合のみ解放する
		if (_cgbg[i] != -1)					// 画像が読み込まれている場合のみ
		{
			DeleteGraph(_cgbg[i]);			// 背景画像の解放
		}
	}
	// サイドアニメーション画像の解放
	for (int i = 0; i < SIDE_ANIMETION; i++)
	{
		// 画像が読み込まれている場合のみ解放する
		if (_cgsideanim[i] != -1)			// 画像が読み込まれている場合のみ
		{
			DeleteGraph(_cgsideanim[i]);	// サイドアニメーション画像の解放 
		}
	}
	// チャットウィンドウ画像の解放
	for (int i = 0; i < CHAT_WINDOW_FRAME; ++i)
	{
		// 画像が読み込まれている場合のみ解放する
		if (_cgchatwindow[i] != -1)			// 画像が読み込まれている場合のみ
		{
			DeleteGraph(_cgchatwindow[i]);	// チャットウィンドウ画像の解放
		}
	}
	// オペレータ画像の解放
	for (int i = 0; i < OPERATOR_FRAME; ++i)
	{
		// 画像が読み込まれている場合のみ解放する
		if (_cgoperator[i] != -1)			// 画像が読み込まれている場合のみ
		{
			DeleteGraph(_cgoperator[i]);	// オペレータ画像の解放
		}
	}
	// オペレータ2画像の解放
	for (int i = 0; i < OPERATOR2_FRAME; ++i)
	{
		// 画像が読み込まれている場合のみ解放する
		if (_cgoperator2[i] != -1)			// 画像が読み込まれている場合のみ
		{
			DeleteGraph(_cgoperator2[i]);	// オペレータ2画像の解放
		}
	}
	// シナリオボイスの解放
	if (_scenario4)							// シナリオ4ボイスの解放
	{
		_scenario4->Stop();					// 再生中なら停止
		delete _scenario4;					// メモリ解放
		_scenario4 = nullptr;				// _scenario4をnullptrに
	}
	if (_scenario5)							// シナリオ5ボイスの解放
	{
		_scenario5->Stop();					// 再生中なら停止
		delete _scenario5;					// メモリ解放
		_scenario5 = nullptr;				// _scenario5をnullptrに
	}
	if (_scenario6)							// シナリオ6ボイスの解放
	{
		_scenario6->Stop();					// 再生中なら停止
		delete _scenario6;					// メモリ解放
		_scenario6 = nullptr;				// _scenario6をnullptrに
	}
	if (_scenario7)							// シナリオ7ボイスの解放
	{
		_scenario7->Stop();					// 再生中なら停止
		delete _scenario7;					// メモリ解放
		_scenario7 = nullptr;				// _scenario7をnullptrに
	}
	if (_scenario9)							// シナリオ9ボイスの解放
	{
		_scenario9->Stop();					// 再生中なら停止
		delete _scenario9;					// メモリ解放
		_scenario9 = nullptr;				// _scenario9をnullptrに
	}
	if (_scenario10)							// シナリオ10ボイスの解放
	{
		_scenario10->Stop();				// 再生中なら停止
		delete _scenario10;					// メモリ解放
		_scenario10 = nullptr;				// _scenario10をnullptrに
	}
}

// 入力処理
void SceneGameOpeningScenario::Input()
{
	// 何もしない
}

// 計算処理
void SceneGameOpeningScenario::Process()
{
	// 非同期読み込み完了を待ってからBGMを再生する（ロード中はBGMを流さない）
	if (_bgm && !_soundplay)														// BGMが存在し、かつまだ再生していない場合
	{
		// グローバル変数が存在し、かつ非同期読み込みが完了している場合
		if (gGlobal != nullptr && gGlobal->IsLoadFinish() != 0)					// 非同期読み込みが完了している場合
		{
			_bgm->SetVolume(100);												// BGM音量を設定
			_bgm->Play();														// BGM再生
			_soundplay = true;													// 音再生フラグを立てる
		}
	}

	// ステップごとの処理
	switch (_step)
	{
	case 0:
	{
		// スキップしている場合は、強制的に最後のページへ
		if (_skip)
		{
			_step++;														// case 3へ
			return;
		}
		else
		{
			// シナリオページ送り
			if (gPad._trg & PAD_INPUT_1)										// ゲームパッドの1番ボタンが押されたら
			{
				// pageNoに応じて処理を分岐
				switch (_pageno)
				{
				case 0:
				{
					_se->Play();										// SEページ音を再生
					_pageno++;											// 1ページ目へ
					break;
				}
				case 1:
				{
					_se->Stop();										// SEページ音を停止
					_se->Play();										// SEページ音を再生
					_pageno++;											// 2ページ目へ
					break;
				}
				case 2:
				{
					_se->Stop();										// SEページ音を停止
					_se->Play();										// SEページ音を再生
					_scenario4->Play();									// シナリオ4のボイス再生
					_pageno++;											// 3ページ目へ
					break;
				}
				case 3:
				{
					_se->Stop();										// SEページ音を停止
					_se->Play();										// SEページ音を再生
					_scenario4->Stop();									// シナリオ4のボイス停止
					_scenario5->Play();									// シナリオ5のボイス再生
					_pageno++;											// 4ページ目へ
					break;
				}
				case 4:
				{
					_se->Stop();										// SEページ音を停止
					_se->Play();										// SEページ音を再生
					_scenario5->Stop();									// シナリオ5のボイス停止
					_scenario6->Play();									// シナリオ6のボイス再生
					_pageno++;											// 5ページ目へ
					break;
				}
				case 5:
				{
					_se->Stop();										// SEページ音を停止
					_se->Play();										// SEページ音を再生
					_scenario6->Stop();									// シナリオ6のボイス停止
					_scenario7->Play();									// シナリオ7のボイス再生
					_pageno++;											// 6ページ目へ
					break;
				}
				case 6:
				{
					_se->Stop();										// SEページ音を停止
					_se->Play();										// SEページ音を再生
					_scenario7->Stop();									// シナリオ7のボイス停止
					_pageno++;											// 7ページ目へ
					break;
				}
				case 7:
				{
					_se->Stop();										// SEページ音を停止
					_se->Play();										// SEページ音を再生
					_scenario9->Play();									// シナリオ9のボイス再生
					_pageno++;											// 8ページ目へ
					break;
				}
				case 8:
				{
					_se->Stop();										// SEページ音を停止
					_se->Play();										// SEページ音を再生
					_scenario9->Stop();									// シナリオ9のボイス停止
					_scenario10->Play();								// シナリオ10のボイス再生
					_pageno++;											// 9ページ目へ
					break;
				}
				case 9:
				{
					_se->Stop();										// SEページ音を停止
					_scenario10->Stop();								// シナリオ10のボイス停止
					_pageno++;											// 10ページ目へ
					_step++;											// case 1へ
					break;
				}
				break;
				}
			}
		}

		// シナリオスキップ
		if (gPad._trg & PAD_INPUT_3)											// ゲームパッドの3番ボタンが押されたら
		{
			_skip = true;													// スキップフラグを立てる
		}
		break;
	}
	case 1:
	{
		// BGMが再生中かどうか？
		if (_bgm)															// BGMが存在する場合
		{
			_bgm->Stop();													// BGMを停止
		}
		// フェードアウトを開始してからシーン切り替えを行う
		if (gPad._trg & PAD_INPUT_1)											// ゲームパッドの1番ボタンが押されたら
		{
			_oneshot->Play();												// ミッションスタートボイスを再生
			_step++;														// ステップを進める
		}

		break;
	}
	case 2:
	{
		SceneBase* scene = new SceneGameMain(1);							// SceneGameMainへ
		ChangeScene(scene);													// シーンを変更
		break;
	}
	}

	// ステップが0でスキップしていない場合、右端アニメーションを更新する
	if (_step == 0 && !_skip)													//ステップが0でスキップしていない場合
	{
		_sideanimcnt++;															// アニメーションカウントを増やす
		// フレーム切り替え判定
		if (_sideanimcnt >= _sideanimframespan)									// フレーム数に達したら
		{
			_sideanimcnt = 0;													// カウントをリセット
			_sideanimframe = (_sideanimframe + 1) % 4;							// フレームを進める
		}
	}

	// チャットウィンドウアニメーションを更新する
	if (_step == 0 && !_skip)													// ステップが0でスキップしていない場合
	{
		_chatwindowanimecnt++;													// アニメーションカウントを増やす
		// フレーム切り替え判定
		if (_chatwindowanimecnt >= _chatwindowanimspeed)							// フレーム数に達したら
		{
			_chatwindowanimecnt = 0;											// カウントをリセット
			_chatwindowframe = (_chatwindowframe + 1) % CHAT_WINDOW_FRAME;		// フレームを進める
		}
	}

	// オペレータアニメーションを更新する
	if (_step == 0 && !_skip)													// ステップが0でスキップしていない場合
	{
		_operatoranimecnt++;													// アニメーションカウントを増やす
		// フレーム切り替え判定
		if (_operatoranimecnt >= _operatoranimspeed)								// フレーム数に達したら
		{
			_operatoranimecnt = 0;												// カウントをリセット
			_operatorframe = (_operatorframe + 1) % OPERATOR_FRAME;				// フレームを進める
		}
	}

	// オペレータ2アニメーションを更新
	if (_step == 0 && !_skip)													// ステップが0でスキップしていない場合
	{
		_operator2animecnt++;													// アニメーションカウントを増やす
		// フレーム切り替え判定
		if (_operator2animecnt >= _operator2animspeed)							// フレーム数に達したら
		{
			_operator2animecnt = 0;												// カウントをリセット
			_operator2frame = (_operator2frame + 1) % OPERATOR2_FRAME;			// フレームを進める
		}
	}
}

// 描画処理
void SceneGameOpeningScenario::Draw()
{
	// スキップしている場合はミッションスタート画像を描画、そうでなければ通常シナリオ画像を描画
	if(_skip || _pageno >= 10 || _step >= 1)																// スキップしている場合
	{
		DrawGraph(0, 0, _cgbg[10], TRUE);									// ミッションスタート画像を描画
		DrawGraph(651, 770, _cgsidebg, TRUE);									// 右端画像を描画
	}
	else
	{
		DrawGraph(0, 0, _cgbg[_pageno], FALSE);								// 通常シナリオ画像を描画
	}

	// ステップが0でスキップしていない場合、右端アニメーションを描画
	if(!_skip && _step == 0 && _pageno < 10)								// ステップが0でスキップしていない場合、かつ最後のページでない場合
	{
		int sw, sh;
		GetScreenState(&sw, &sh, nullptr);									// 画面サイズを取得
		int gh = _cgsideanim[_sideanimframe];								// 現在のフレームの画像を取得
		// 右下に表示
		if(gh != -1)														// 画像が読み込まれている場合のみ描画
		{
			int w, h;
			GetGraphSize(gh, &w, &h);										// 画像のサイズを取得
			int x = sw - w - _margin-70;										// 右端に余白を空けて表示
			int y = sh - h - _margin-10;										// 下端に余白を空けて表示
			DrawGraph(x, y, gh, TRUE);										// サイドアニメーションを描画
		}
	}

	// チャットウィンドウアニメーションの描画
	{
		int handle = _cgchatwindow[_chatwindowframe];						// 現在のフレームの画像を取得
		// 画像が読み込まれている場合のみ描画
		if(!_skip && _step == 0 && _pageno < 10)
		{
			int handle = _cgchatwindow[_chatwindowframe];						// 現在のフレームの画像を取得
			// 画像が読み込まれている場合のみ描画
			if(handle != -1)													// 画像が読み込まれている場合のみ
			{
				DrawGraph(_chatwindow_x, _chatwindow_y, handle, TRUE);			// チャットウィンドウアニメを描画
			}
		}
	}

	// オペレータアニメーションの描画
	if(!_skip && _step == 0 && (_pageno == 4 || _pageno == 5 || _pageno == 7 || _pageno == 8 || _pageno == 9 || _pageno == 10))
	{
		int opHandle = _cgoperator[_operatorframe];							// 現在のフレームの画像を取得
		// 画像が読み込まれている場合のみ描画
		if(opHandle != -1)													// 画像が読み込まれている場合のみ
		{
			DrawGraph(_operator_x, _operator_y, opHandle, TRUE);			// オペレータアニメーションを描画
		}
	}

	// オペレータ2アニメーションの描画
	if(!_skip && _step == 0 && _pageno == 6)								// オペレータ2はスキップしていない場合、かつステップが0でシナリオ2ページ目の時のみ描画
	{
		int op2Handle = _cgoperator2[_operator2frame];						// 現在のフレームの画像を取得
		// 画像が読み込まれている場合のみ描画
		if(op2Handle != -1)													// 画像が読み込まれている場合のみ
		{
			DrawGraph(_operator2_x, _operator2_y, op2Handle, TRUE);			// オペレータ2アニメーションを描画
		}
	}
}