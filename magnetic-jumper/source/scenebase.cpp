#include "DxLib.h"
#include "winmain.h"
#include "gamemain.h"
#include "scenebase.h"

// コンストラクタ
SceneBase::SceneBase()
{
	_bgm = nullptr;			// BGMの初期化
	_oneshot = nullptr;		// ボイスの初期化
	_se = nullptr;			// SEの初期化
	_soundplay = false;		// BGM再生フラグの初期化
	_pageno = 0;			// 現在のページ番号の初期化
	_step = 0;				// 初期化ステップの初期化
	_stepcnt = 0;			// 初期化ステップカウンタの初期化
	_stageno = 0;			// ステージ番号の初期化
	_skip = false;          // シナリオスキップフラグの初期化
	_stopcnt = 0;			// 処理停止用カウンタの初期化
	_enddelay = 0;			// エンドロールの遅延の初期化
	_modeselect = false;	// モード選択の初期化
	_easymode = false;		// イージーモードの初期化
}

// デストラクタ
SceneBase::~SceneBase()
{ 
	if(_bgm)						// BGMが存在する場合
	{
		_bgm->Stop();				// BGMを停止
		gSndServer.Del(_bgm);		// サウンドサーバーから削除
	}

	if(_oneshot)
	{
		gSndServer.Del(_oneshot);	// サウンドサーバーから削除
	}

	if(_se)							// SEが存在する場合
	{
		_se->Stop();				// SEを停止
		gSndServer.Del(_se);		// サウンドサーバーから削除
	}

}

// 入力処理
void SceneBase::Input() 
{
	// 何もしない
}

// 計算処理
void SceneBase::Process() 
{
	// 何もしない
}

// 描画処理
void SceneBase::Draw() 
{
	// 何もしない
}
