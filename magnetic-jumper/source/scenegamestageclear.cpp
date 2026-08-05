/*********************************************************************/
// * \file   scenegamestageclear.cpp
// * \brief  ステージクリアクラス
// *
// * \author 鈴木裕稀
// * \date   2025/9/18
 /*********************************************************************/

#include "gamemain.h"
#include "scenegamestageclear.h"
#include "scenegamemiddlescenario.h"
#include <string>

// コンストラクタ
SceneGameStageClear::SceneGameStageClear(int stageNo)
{
	_stageno = stageNo;													// ステージ番号を設定
	_soundplay = false;													// 音の再生フラグを立てる
	_se = new SoundItemSE("res/se/ClearSe.mp3", "stageclear");			// ステージクリアSEの読み込み
	_moviestarted = false;												// ムービー再生開始するかどうか
	_movieended = false;												// ムービー終了したかどうか
	_moviestopcnt = 0;													// ムービー終了後の待機時間
	_cgpress = LoadGraph("res/Pres_A.png");												// スキップボタン画像の読み込み
	_skip_x = 651;
	_skip_y = 770;
	_cgmovie = OpenMovieToGraph("res/movie/StageClear.mp4");			// ステージクリア動画の読み込み

	ColorFadeIn(20);													// 20フレームでフェードイン
}

// デストラクタ
SceneGameStageClear::~SceneGameStageClear()
{
	// ムービーが存在すれば解放
	if(_cgmovie != -1)
	{
		DeleteGraph(_cgmovie);
		_cgmovie = -1;
	}
	DeleteGraph(_cgpress);					// スキップボタン画像の解放
	if(_se)
	{
		delete _se;
		_se = nullptr;
	}
}

// 入力処理
void SceneGameStageClear::Input()
{
	// 何もしない（Process 側で PAD_INPUT_1 を扱う）
}

// 更新処理
void SceneGameStageClear::Process()
{
	// 非同期読み込み完了を待ってからSEを再生する（ロード中はSEを流さない）
	if(_se && !_soundplay)
	{
		if(gGlobal != nullptr && gGlobal->IsLoadFinish() != 0)
		{
			_se->Play();
			_soundplay = true;
		}
	}

	// ムービーの再生管理（ムービーがロードされている場合）
	if(_cgmovie != -1 && !_movieended)
	{
		int state = GetMovieStateToGraph(_cgmovie); // ムービーの再生状態を取得
		if(!_moviestarted)
		{
			// 再生が停止している（0）なら再生開始
			if(state == 0)
			{
				PlayMovieToGraph(_cgmovie);
				_moviestarted = true;
			}
		}
		else
		{
			// 再生が停止したらムービー終了処理を行い、ステージごとにシーン遷移
			if(state == 0)
			{
				_movieended = true;
				DeleteGraph(_cgmovie);
				_cgmovie = -1;
				_moviestopcnt = 0;

				// SE を止めてからシーン遷移
				if(_se) { _se->Stop(); }

				switch(_stageno)
				{
				case 1:
				{
					SceneBase* scene = new SceneGameMiddleScenario(1);
					ChangeScene(scene);
					return;
				}
				case 2:
				{
					SceneBase* scene = new SceneGameMiddleScenario(2);
					ChangeScene(scene);
					return;
				}
				default:
				{
					// デフォルトの遷移先があれば追加
					SceneBase* scene = new SceneGameMiddleScenario(_stageno);
					ChangeScene(scene);
					return;
				}
				}
			}
		}
	}

	// ユーザーが PAD_INPUT_1 を押したら即座にムービーを止めてシーン遷移（スキップ）
	if(gPad._trg & PAD_INPUT_1)
	{
		// ムービーが存在すれば停止して解放
		if(_cgmovie != -1)
		{
			DeleteGraph(_cgmovie);
			_cgmovie = -1;
			_moviestarted = false;
			_movieended = true;
		}

		// SE 停止
		if(_se) { _se->Stop(); }

		// ステージ番号に応じてシーン遷移
		switch(_stageno)
		{
		case 1:
		{
			SceneBase* scene = new SceneGameMiddleScenario(1);
			ChangeScene(scene);
			break;
		}
		case 2:
		{
			SceneBase* scene = new SceneGameMiddleScenario(2);
			ChangeScene(scene);
			break;
		}
		default:
		{
			SceneBase* scene = new SceneGameMiddleScenario(_stageno);
			ChangeScene(scene);
			break;
		}
		}
	}
}

// 描画処理
void SceneGameStageClear::Draw()
{
	// 動画の描画
	if(_cgmovie != -1)
	{
		DrawGraph(0, 0, _cgmovie, TRUE);
	}

	// スキップボタンの描画
	if(_cgmovie != -1)								// 動画が有効で、かつスキップしていない場合
	{
		int movieState = GetMovieStateToGraph(_cgmovie);		// 動画が再生中かチェック
		// 動画が再生中ならスキップボタンを描画
		if(movieState == 1)												// 動画が再生中なら
		{
			DrawGraph(_skip_x, _skip_y, _cgpress, TRUE);					// スキップボタンの描画
		}
	}
}