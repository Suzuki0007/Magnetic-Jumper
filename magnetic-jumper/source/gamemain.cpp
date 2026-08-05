/*********************************************************************/
// * \file   gamemain.cpp
// * \brief  sceneの呼び出し
// *
// * \author 鈴木裕稀
// * \date   2025/7/26
/*********************************************************************/


#include <DxLib.h>			// DXライブラリのヘッダファイル
#include "winmain.h"		// DXライブラリの初期化とゲームのメインループを実行する関数のヘッダファイル
#include "gamemain.h"       // ゲームのメインループを実行する関数のヘッダファイル
#include "mymath.h"			// mymathのヘッダファイル
#include "scenegameendingscenario.h" // エンディングシナリオのヘッダファイル
#include "scenegameclear.h" // ゲームクリアのヘッダファイル
#include "sceneinit.h"		// ロゴのヘッダファイル
#include "scenegamemain.h"  // メインシーンのヘッダファイル
#include "scenegametitle.h" // タイトルのヘッダファイル
#include "fps.h"			// FPSのヘッダファイル
#include "global.h"			// グローバル変数のヘッダファイル

#include <thread>
#include <atomic>


//
// 定数・構造体定義
//


//
// グローバル変数宣言
//

// ゲーム情報
GamePad	gPad;					// ゲームパッドの情報
SoundServer gSndServer;		// サウンドサーバー

Global* gGlobal;		// グローバル変数


// Sceneポインタ
SceneBase* gScene;		// ポインタなのでnewするまで実体は無い

// Sceneの切り替え用
SceneBase* gNewScene = NULL;	// NULL以外がセットされていたら、シーンを切り替える

// グローバル変数として宣言
std::atomic<bool> s_globalLoadDone;

// Sceneを変更する
void ChangeScene(SceneBase* scene) 
{
	gNewScene = scene;		// 次のシーンをセット
}

// カラーマスク用
int gColorMaskR = 0;	// カラーマスクの赤成分
int gColorMaskG = 0;	// カラーマスクの緑成分
int gColorMaskB = 0;	// カラーマスクの青成分
int gColorMaskA = 0;	// カラーマスクのアルファ成分

// 指定の色をカラーマスク
void ColorMask(int colorR, int colorG, int colorB, int colorA) 
{
	gColorMaskR = colorR;	// 赤成分をセット
	gColorMaskG = colorG;	// 緑成分をセット
	gColorMaskB = colorB;	// 青成分をセット
	gColorMaskA = colorA;	// アルファ成分をセット
}

//フェードイン用
int gColorFadeStR;	// フェードインの開始赤
int gColorFadeStG;	// フェードインの開始緑
int gColorFadeStB;	// フェードインの開始青
int gColorFadeStA;	// フェードインの開始アルファ

// フェードアウト用
int gColorFadeEdR;	// フェードアウトの終了赤
int gColorFadeEdG;	// フェードアウトの終了緑
int gColorFadeEdB;	// フェードアウトの終了青
int gColorFadeEdA;	// フェードアウトの終了アルファ

// フェードのフレームカウント数
int gFadeFrames = 0;	// フェードのフレーム数
int gFadeCnt = 0;		// フェードのカウンタ


//指定の色にフェードアウト(カラーマスク使用, alph=255にする)
void ColorFadeOut(int colorR, int colorG, int colorB, int frames)
{
	//フェード開始値
	gColorFadeStR = gColorMaskR;	// 現在のカラーマスクの赤をセット
	gColorFadeStG = gColorMaskG;	// 現在のカラーマスクの緑をセット
	gColorFadeStB = gColorMaskB;	// 現在のカラーマスクの青をセット
	gColorFadeStA = gColorMaskA;	// 現在のカラーマスクのアルファをセット

	//フェード終了値
	gColorFadeEdR = colorR;			// フェードアウトの赤をセット
	gColorFadeEdG = colorG;			// フェードアウトの緑をセット
	gColorFadeEdB = colorB;			// フェードアウトの青をセット
	gColorFadeEdA = 255;			// フェードアウトのアルファをセット

	//フェードカウンタ
	gFadeFrames = frames;			// フェードのフレーム数をセット
	gFadeCnt = 0;					// フェードのカウンタを初期化
}

//現在のカラーマスクからフェードイン(カラーマスク使用, alph=0にする)
void ColorFadeIn(int frames)
{
	//フェード開始値
	gColorFadeStR = gColorMaskR;	// 現在のカラーマスクの赤をセット
	gColorFadeStG = gColorMaskG;	// 現在のカラーマスクの緑をセット
	gColorFadeStB = gColorMaskB;	// 現在のカラーマスクの青をセット
	gColorFadeStA = gColorMaskA;	// 現在のカラーマスクのアルファをセット

	//フェード終了値
	gColorFadeEdR = gColorMaskR;	// フェードインの赤をセット
	gColorFadeEdG = gColorMaskG;	// フェードインの緑をセット
	gColorFadeEdB = gColorMaskB;	// フェードインの青をセット
	gColorFadeEdA = 0;				// フェードインのアルファをセット

	//フェードカウンタ
	gFadeFrames = frames;			// フェードのフレーム数をセット
	gFadeCnt = 0;					// フェードのカウンタを初期化
}

//フェードインアウトは終了したか？
//戻り値: 1 = フェード中, 0 = フェード終了(もしくは開始前)
int IsColorFade()
{
	if(gFadeCnt < gFadeFrames)
	{
		return 1; // フェード中
	}
	return 0; // フェード終了
}

//クロスフェード用
int gCgCrossFade = -1;			// 画像を取り込んだ画像の初期化
int gCrossFadeA = 0;			// クロスフェードのアルファ値
int gCrossFadeFrames = 0;		// クロスフェードのフレーム数
int gCrossFadeCnt = 0;			// クロスフェードのカウント

//クロスフェード用画像の削除
void DeleteCrossFadeCg()
{
	if(gCgCrossFade != -1)
	{
		//画像を削除
		DeleteGraph(gCgCrossFade);		// 取り込んだ画像を削除
		gCgCrossFade = -1;				// 画像ハンドルを初期化
	}
}

//現在の画面からクロスフェードアウト
void CrossFadeOut(int frames)
{
	DeleteCrossFadeCg();		// クロスフェード用画像の削除

	//画像サイズと同じスクリーンの作成
	gCgCrossFade = MakeGraph(SCREEN_W, SCREEN_H);	// 画面サイズのグラフィックハンドルを作成

	//画面に表示されている画像の取り込み
	GetDrawScreenGraph(0, 0, SCREEN_W, SCREEN_H, gCgCrossFade);		// 画面の内容をグラフィックハンドルに取り込む

	//フェードカウンタ
	gCrossFadeFrames = frames;		// クロスフェードのフレーム数をセット
	gCrossFadeCnt = 0;				// クロスフェードのカウンタを初期化
}

//クロスフェードアウトは終了したか?
//戻り値: 1 = フェード中、 0 = フェード終了(もしくは開始前)
int IsCrossFade()
{
	if(gCrossFadeCnt < gCrossFadeFrames)
	{
		return 1;		// クロスフェード中
	}
	return 0;		// クロスフェード終了
}

// アプリの初期化
// 起動時に1回だけ実行される
void AppInit() 
{
	gGlobal = new Global(); // グローバル変数の実体を作る
	// グローバルデータのロード（重い処理は別スレッドへ投げる）
	SetUseASyncLoadFlag(TRUE);	// 非同期読み込みフラグを有効にする

	// 別スレッドでロードを開始し、完了時にフラグを立てる
	s_globalLoadDone.store(false);// フラグを初期化
	std::thread([]() {// 別スレッドでロードを実行
		gGlobal->Load();// グローバルデータのロード
		s_globalLoadDone.store(true);// ロード完了フラグを立てる
		}).detach();// スレッドをデタッチしてバックグラウンドで実行

	gNewScene = NULL;					// 次のシーンを初期化する
	gScene = new SceneInit();		// Sceneの実体を作る
	//gScene = new SceneGameTitle();	// Sceneの実体を作る
	//gScene = new SceneGameMain(1);	// Sceneの実体を作る
}

// アプリの解放
// 終了時に1回だけ実行される
void AppRelease() 
{
	DeleteCrossFadeCg();	// クロスフェード用画像の削除
	delete gGlobal;	// グローバル変数の削除
	delete gScene;	// Sceneを削除する
}


//
// フレーム処理。1フレームに1回ずつ実行される
//

// フレーム処理：入力
void FrameInput()
{
	gPad.Input();	// ゲームパッドの入力を更新

	// Sceneの入力呼び出し
	gScene->Input();	// 現在のSceneの入力を呼び出す
}

// フレーム処理：計算
void FrameProcess() 
{
	// Sceneの計算呼び出し
	gScene->Process();		// 現在のSceneの計算を呼び出す

	//サウンドサーバの更新
	gSndServer.Update();	// サウンドサーバの更新を呼び出す

	//クロスフェード画像のフェードアウト
	if(IsCrossFade() != 0)
	{
		gCrossFadeCnt++;																															// クロスフェードのカウンタを進める
		gCrossFadeA = static_cast<int>(EasingLinear(static_cast<float>(gCrossFadeCnt), 255.0f, 0.0f, static_cast<float>(gCrossFadeFrames)));		// アルファの補間
	}

	//カラーマスクのフェードインアウト
	if(IsColorFade() != 0)
	{
		gFadeCnt++; // フェードのカウンタを進める
		gColorMaskR = static_cast<int>(EasingLinear(static_cast<float>(gFadeCnt), static_cast<float>(gColorFadeStR), static_cast<float>(gColorFadeEdR), static_cast<float>(gFadeFrames))); // 赤の補間
		gColorMaskG = static_cast<int>(EasingLinear(static_cast<float>(gFadeCnt), static_cast<float>(gColorFadeStG), static_cast<float>(gColorFadeEdG), static_cast<float>(gFadeFrames))); // 緑の補間
		gColorMaskB = static_cast<int>(EasingLinear(static_cast<float>(gFadeCnt), static_cast<float>(gColorFadeStB), static_cast<float>(gColorFadeEdB), static_cast<float>(gFadeFrames))); // 青の補間
		gColorMaskA = static_cast<int>(EasingLinear(static_cast<float>(gFadeCnt), static_cast<float>(gColorFadeStA), static_cast<float>(gColorFadeEdA), static_cast<float>(gFadeFrames))); // アルファの補間
	}

	//// FPSの更新
	fps_wait();	// FPSの待機処理
}

// フレーム処理：描画
void FrameDraw() 
{

	ClearDrawScreen();	// 画面を初期化する

	// Sceneの描画呼び出し
	gScene->Draw();

	//クロスフェード画像の上乗せ
	if(gCrossFadeA > 0 && gCgCrossFade != -1)
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, gCrossFadeA);		// 半透明モードに設定
		DrawGraph(0, 0, gCgCrossFade, FALSE);					// クロスフェード画像を描画
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);				// ブレンドモードを元に戻す
	}

	// カラーマスク
	if(gColorMaskA > 0)
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, gColorMaskA);											//半透明モード
		DrawBox(0, 0, SCREEN_W, SCREEN_H, GetColor(gColorMaskR, gColorMaskB, gColorMaskG), TRUE);	// 画面全体にカラーマスクを描画
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, gColorMaskA);										// ブレンドモードを元に戻す
	}

	ScreenFlip();	// 裏画面の内容を表画面に反映させる
}


void GameMain()
{
	AppInit();	// 初期化

	// 1フレームループを組む ----------------------------------------------------------
	while(ProcessMessage() == 0)		// プログラムが終了するまでループ
	{
		// シーンを切り替えるか？
		if(gNewScene != NULL)
		{
			delete gScene;		// 今のシーンを削除する
			gScene = gNewScene;	// 受け取ったシーンをポインタセット
			gNewScene = NULL;	// 次のシーンを初期化する
		}

		FrameInput();	// 入力
		FrameProcess();	// 計算
		FrameDraw();	// 描画
	}

	AppRelease();	// 解放
}

