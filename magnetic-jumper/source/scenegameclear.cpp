/*********************************************************************/
 // * \file   scenegameclear.cpp
 // * \brief  ゲームクリアクラス
 // *
 // * \author 鈴木裕稀
 // * \date   2025/8/2
  /*********************************************************************/

#include "DxLib.h"
#include "gamemain.h"
#include "sceneinit.h"
#include "scenegameclear.h"

// コンストラクタ
SceneGameClear::SceneGameClear()
{
	_step = 0;																// ステップを初期化
	_stopcnt = 0;															// ストップカウントを初期化
	_endmovie = OpenMovieToGraph("res/movie/EndCredits.mp4", TRUE);			// エンドロール動画の読み込み

	_enddelay = 0;															// エンドロールの遅延を初期化
	ColorFadeIn(30);														// フェードイン開始
}

// デストラクタ
SceneGameClear::~SceneGameClear()
{
	// 動画が有効なら解放
	if(_endmovie != -1)			// 動画が有効な場合
	{
		DeleteGraph(_endmovie);		// 動画を削除
	}
}

// 入力処理
void SceneGameClear::Input()
{
	// A ボタンで動画をスキップしてフェードアウト → SceneInit へ遷移
	if(gPad._trg & PAD_INPUT_3)
	{
		// 再生中の動画があれば停止して解放する
		if(_endmovie != -1)
		{
			DeleteGraph(_endmovie);
			_endmovie = -1;
		}

		// フェードアウト開始（30フレーム）
		ColorFadeOut(0, 0, 0, 30);

		// 直接ステップ1へ移行してフェード完了待ちにする
		_step = 1;
	}
}

// 計算処理
void SceneGameClear::Process()
{
	// 非同期読み込み完了を待ってからBGMを再生する（ロード中はBGMを流さない）
	if(_bgm && !_soundplay)											// BGMが存在し、まだ再生していない場合
	{
		// グローバル変数が有効で、読み込みが完了しているか確認
		if(gGlobal != nullptr && gGlobal->IsLoadFinish() != 0)			// グローバル変数が有効で、読み込みが完了している場合
		{
			_soundplay = true;											// 再生フラグを立てる
		}
	}

	// ステップごとの処理
	switch(_step)
	{
	case 0:
	{
		// 動画が有効かチェック
		if(_endmovie != -1)											// 動画が有効な場合
		{
			// エンドロール動画の再生がまだなら再生開始
			if(GetMovieStateToGraph(_endmovie) == 0)				// 動画が再生されていない場合
			{
				PlayMovieToGraph(_endmovie);						// エンドロール動画の再生
			}
			_enddelay++;											// エンドロールの遅延を進める
			if(_enddelay > 60)										// 1秒遅延したら
			{
				_step++;											// ステップを進める
			}
		}
		break;
	}
	case 1:
	{
		// 動画の再生が終了したかチェック
		// 修正: 動画が存在しない（ユーザーによる削除／スキップ）場合も終了扱いにする
		if(_endmovie == -1 || GetMovieStateToGraph(_endmovie) == 0)	// 動画が無いか再生が終了したら
		{
			// フェードアウト中
			if(IsColorFade() == 0)									// フェードアウトが終了したら
			{
				_stopcnt = 0;										// ステップカウンタをリセット
				_step++;											// ステップを進める
			}
		}
		break;
	}
	case 2:
	{
		//待機処理
		_stopcnt++;													// ステップカウンタを進める
		// 一定時間経過したらタイトルシーンへ遷移
		if(_stopcnt >= 60)											// 60フレーム経過したら
		{
			SceneBase* scene = new SceneInit();						// ロゴへ
			ChangeScene(scene);										// シーンを変更
		}
		break;
	}
	}
}

// 描画処理
void SceneGameClear::Draw()
{
	// ステップが有効な範囲内かチェック
	if(_step >= 0 && _step <= 1)										// ステップが有効な範囲内の場合
	{
		// ハンドルが有効で、再生状態なら描画
		if(_endmovie != -1 && GetMovieStateToGraph(_endmovie) == 1)		// 動画が有効で、再生状態の場合
		{
			DrawGraph(0, 0, _endmovie, TRUE);							// エンドロール動画を描画
		}
	}
}