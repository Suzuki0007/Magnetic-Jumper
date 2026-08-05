/*********************************************************************/
// * \file   sceneint.cpp
// * \brief  ロゴクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/30
 /*********************************************************************/

#include "gamemain.h"
#include "sceneinit.h"
#include "sceneteamlogo.h"

// コンストラクタ
SceneInit::SceneInit()
{
	_cgbg = LoadGraph("res/AMGlogo.png");												// ロゴの背景画像の読み込み
	_step = 0;																			// 初期化ステップの初期化
	_stepcnt = 0;																		// 初期化ステップカウント

	_oneshot = new SoundItemOneShot("res/voice/ne-su/PL_AMG.wav", "ネースボイス");		// ネースボイス
	_oneshot2 = new SoundItemOneShot("res/voice/nabi/AMGcall.wav", "ナビボイス");		// ナビボイス

	_voicechoice = GetRand(1);															// ボイス選択(0:ネース, 1:ナビ)

	ColorMask(0, 0, 0, 255);															// カラーマスク(黒)を設定
}

// デストラクタ
SceneInit::~SceneInit()
{
	DeleteGraph(_cgbg);			// 背景画像の解放
	// ネースボイスの解放
	if(_oneshot)				// ボイスが存在する場合
	{ 
		delete _oneshot;		// メモリ解放
		_oneshot = nullptr;		// ポインタをnullptrに設定
	}
	// ナビボイスの解放
	if(_oneshot2)				// ボイスが存在する場合
	{ 
		delete _oneshot2;		// メモリ解放
		_oneshot2 = nullptr;	// ポインタをnullptrに設定
	}
}

// 入力
void SceneInit::Input()
{
	//何もしない
}

// 処理
void SceneInit::Process()
{
	// ステップごとの処理
	switch (_step)
	{
		case 0:
		{
			//フェードイン開始
			ColorFadeIn(60);								// 60フレームでフェードイン

			// 選ばれたボイスを再生
			if(_voicechoice == 0)							// ネースボイス
			{
				_oneshot->Play();							// ボイス再生
			}
			else											// ナビボイス
			{
				_oneshot2->Play();							// ボイス再生
			}

			_step++;										// ステップを進める
			break;
		}
		case 1:
		{
			//フェードイン中
			if(IsColorFade() == 0)							// フェードインが終了したら
			{
				//フェードイン終了
				_step++;									// ステップを進める
				_stepcnt = 0;								// ステップカウンタを初期化
			}
			break;
		}
		case 2:
		{
			//通常処理
			_stepcnt++;										// ステップカウンタを進める
			// 60フレーム経過したら次のステップへ
			if(_stepcnt > 60)								// 60フレーム経過したら
			{
				//フェードアウト開始
				ColorFadeOut(0, 0, 0, 60);					// 60フレームでフェードアウト
				_step++;									// ステップを進める
			}
			break;
		}
		case 3:
		{
			//フェードアウト中
			if(IsColorFade() == 0)							// フェードアウトが終了したら
			{
				//フェードアウト終了
				SceneBase* scene = new SceneTeamLogo();		// チームロゴシーンへ変更
				ChangeScene(scene);							// シーンを変更
			}
			break;
		}

	}
}

// 描画
void SceneInit::Draw()
{
	DrawGraph(0, 0, _cgbg, FALSE);			// 背景画像を描画
}
