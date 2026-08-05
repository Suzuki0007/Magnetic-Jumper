#include "sceneintroduction.h"
#include "gamemain.h"
#include "scenegametitle.h"

// コンストラクタ
SceneIntroDuction::SceneIntroDuction()
{
	_step = 0;																			// ステップの初期化
	_stopcnt = 0;																		// ステップカウント
	_skip = false;																		// 動画スキップフラグ
	_introductionmovie = OpenMovieToGraph("res/movie/IntroductionMove.mp4", TRUE);		// 紹介ムービーの読み込み
	_cgskip = LoadGraph("res/XSKIP.png");												// スキップボタン画像の読み込み
	_skip_x = 1735;																		// スキップボタンのX座標
	_skip_y = 1015;																		// スキップボタンのY座標
	ColorFadeIn(30);																	// 30フレームでフェードイン
}

// デストラクタ
SceneIntroDuction::~SceneIntroDuction()
{
	// 動画が有効なら解放
	if(_introductionmovie != -1)			// 動画が有効なら解放
	{
		DeleteGraph(_introductionmovie);	// 動画の解放
	}
	DeleteGraph(_cgskip);					// スキップボタン画像の解放
}

// 入力
void SceneIntroDuction::Input()
{
	// 何もしない
}

// 処理
void SceneIntroDuction::Process()
{
	// ステップごとの処理
	switch(_step)
	{
		case 0:
		{
			// 動画が有効かチェック
			if(_introductionmovie != -1)															// 動画が有効なら
			{
				if(GetMovieStateToGraph(_introductionmovie) == 0)									// 動画が停止状態なら
				{
					PlayMovieToGraph(_introductionmovie);											// 紹介ムービーの再生
				}
				_stopcnt++;																			// ステップカウントを進める
				// 1秒（60フレーム）経過したら次のステップへ
				if(_stopcnt > 60)																	// 1秒（60フレーム）経過したら
				{
					_step++;																		// ステップを進める
				}
			}
			break;
		}
		case 1:
		{
			// スキップボタン押下でフェードアウト開始
			if((gPad._trg & PAD_INPUT_3) && !_skip)													// 3ボタンが押されたら、かつまだスキップしていない場合
			{
				_skip = true;																		// スキップフラグを立てる
				ColorFadeOut(0, 0, 0, 30);															// 黒へ30フレームでフェードアウト
			}

			// スキップフラグが立っている場合の処理
			if(_skip)																				// スキップフラグが立っていたら
			{
				// フェードアウトが終了したか確認
				if(IsColorFade() == 0)																// フェードアウトが終了したら
				{
					// 動画が有効なら解放
					if(_introductionmovie != -1)													// 動画が有効ならば
					{
						DeleteGraph(_introductionmovie);											// 動画を解放
					}
					_stopcnt = 0;																	// ステップカウントを初期化
					_step++;																		// 次のステップへ
				}
			}
			else
			{
				// スキップフラグが立っていない場合、動画の終了を待つ
				if(_introductionmovie != -1 && GetMovieStateToGraph(_introductionmovie) == 0)		// 動画が有効で、かつ動画が停止状態なら
				{
					// 動画が終了したのでフェードアウト開始
					if(IsColorFade() == 0)															// フェードアウトが終了したら
					{
						_stopcnt = 0;																// ステップカウントを初期化
						_step++;																	// 次のステップへ
					}
				}
			}
			break;
		}
		case 2:
		{
			//待機処理
			_stopcnt++;																				// ステップカウンタを進める
			// 60フレーム経過したらタイトルへ遷移
			if(_stopcnt >= 60)																		// 60フレーム経過したら
			{
				// タイトルシーンに遷移
				SceneBase* scene = new SceneGameTitle();											// タイトルへ
				ChangeScene(scene);																	// シーンを変更
			}
			break;
		}
	}
}

// 描画
void SceneIntroDuction::Draw()
{
	// 動画が有効なら描画
	if(_introductionmovie != -1)										// 動画が有効なら
	{
		DrawGraph(0, 0, _introductionmovie, TRUE);						// 動画の描画
	}

	// スキップボタンの描画
	if(_introductionmovie != -1 && !_skip)								// 動画が有効で、かつスキップしていない場合
	{
		int movieState = GetMovieStateToGraph(_introductionmovie);		// 動画が再生中かチェック
		// 動画が再生中ならスキップボタンを描画
		if(movieState == 1)												// 動画が再生中なら
		{
			DrawGraph(_skip_x, _skip_y, _cgskip, TRUE);					// スキップボタンの描画
		}
	}
}