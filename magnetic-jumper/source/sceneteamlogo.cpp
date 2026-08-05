#include "sceneteamlogo.h"
#include "gamemain.h"
#include "sceneintroduction.h"
#include "scenegametitle.h"

// コンストラクタ
SceneTeamLogo::SceneTeamLogo()
{
	_cgbg = LoadGraph("res/TeamLogo.png");		// チームロゴの背景画像の読み込み
	_step = 0;									// 初期化ステップ
	_stepcnt = 0;								// ステップカウント
	ColorMask(0, 0, 0, 255);					// カラーマスクの設定(黒)
}

// デストラクタ
SceneTeamLogo::~SceneTeamLogo()
{
	DeleteGraph(_cgbg);		// 背景画像の解放
}

// 入力
void SceneTeamLogo::Input()
{
	//何もしない
}

// 処理
void SceneTeamLogo::Process()
{
	// ステップごとの処理
	switch (_step)
	{
		case 0:
		{
			//フェードイン開始
			ColorFadeIn(60);									// 60フレームでフェードイン
			_step++;											// ステップを進める
			break;
		}
		case 1:
		{
			//フェードイン中
			if(IsColorFade() == 0)								// フェードインが終了したか確認
			{
				//フェードイン終了
				_step++;										// ステップを進める
				_stepcnt = 0;									// ステップカウンタを初期化
			}
			break;
		}
		case 2:
		{
			//ロゴ表示中
			_stepcnt++;											// ステップカウンタを進める
			if(_stepcnt > 60)									// 1秒間表示したかどうか？
			{
				_step++;										// ステップを進める
			}
			break;
		}
		case 3:
		{
			//フェードアウト開始
			ColorFadeOut(0, 0, 0, 60);							// 60フレームでフェードアウト
			_step++;											// ステップを進める
			break;
		}
		case 4:
		{
			//フェードアウト中
			if(IsColorFade() == 0)								// フェードアウトが終了したか確認
			{
				//フェードアウト終了
				SceneBase* scene = new SceneGameTitle();		// 紹介動画へ
				ChangeScene(scene);								// シーンを変更
			}
			break;
		}
	}
}

// 描画
void SceneTeamLogo::Draw()
{
	DrawGraph(0, 0, _cgbg, FALSE);		// 背景画像の描画
}
