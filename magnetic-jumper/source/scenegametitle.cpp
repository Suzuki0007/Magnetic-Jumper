/*********************************************************************/
 // * \file   scenegametitle.cpp
 // * \brief  タイトルクラス
 // *
 // * \author 鈴木裕稀
 // * \date   2025/7/30
  /*********************************************************************/

#include "gamemain.h"
#include "scenegametitle.h"
#include "scenegameopeningscenario.h"
#include "sceneintroduction.h"
#include "sounditembase.h"

//コンストラクト
SceneGameTitle::SceneGameTitle()
{
	_titlemovie = OpenMovieToGraph("res/movie/title.mp4");								// タイトル動画の読み込み
	_fadeoutmovie = OpenMovieToGraph("res/movie/Title_fadeout.mp4");					// フェードアウト動画の読み込み
	_cgarrow = LoadGraph("res/arrow.png");												// 選択カーソルの画像読み込み
	_cgselect[0] = LoadGraph("res/GameStart.png");										// ゲームスタートの画像読み込み
	_cgselect[1] = LoadGraph("res/Exit&line.png");										// 終了の画像読み込み
	_step = 0;																			//初期化ステップの初期化
	_select = 0;																		// どこに選択されているか
	_stage = Select::START;																// 現在のステージ

	// 追加メンバの初期化
	_choosingDifficulty = false;
	_difficulty = Difficulty::NORMAL;

	ColorFadeIn(30);																	// 30フレームでフェードイン

	_bgm = new SoundItemBGM("res/bgm/BGM_Title.mp3", "BGM_FANTASY_01");					// BGMの読み込み
	_bgm->SetVolume(0);																	// 音量設定
	_bgm->Play();																		// BGM再生

	_oneshot = new SoundItemOneShot("res/voice/ne-su/Title.wav", "Title");				// タイトルボイスの読み込み
	_oneshot->Play();																	// タイトルボイス再生

	_se = new SoundItemSE("res/se/SE_AButton.mp3", "ボタン");							// 決定音の読み込み
	_secursormove = new SoundItemSE("res/se/se_title_cursor.mp3", "cursor_move");		// カーソル移動音の読み込み

	_itemscale[0] = 0.9f;																// メニュー項目の拡大率
	_itemscale[1] = 0.9f;																// メニュー項目の拡大率

	_titlemoviestarted = false;															// タイトルムービーの開始フラグ
	_titlemovieended = false;															// タイトルムービーの終了フラグ
	_titlemoviestopcnt = 0;																// タイトルムービー終了後の待機カウント
	_usestart = false;																	// Start を押して開始したかどうか

	_fadeoutmoviestarted = false;														// フェードアウトムービーの開始フラグ
	_fadeoutmovieended = false;															// フェードアウトムービーの終了フラグ
	_fadeoutmoviestopcnt = 0;															// フェードアウトムービー終了後の待機カウント

	_useselectcgbg = false;																// 選択画像を表示するかどうか

	_waitframes = 30;																	// 何フレーム待つか

	_selscale = 1.0f;																	// 選択されているメニュー項目の拡大率
	_lerp = 0.20f;																		// メニュー項目の拡大率の補間係数

	_base_x = 610;																		// メニュー項目のX座標
	_base_y = 735;																		// メニュー項目のY座標
	_offset_y = 100;																	// メニュー項目の間隔

	// 難易度画像読み込み（パスはプロジェクトの実ファイルに合わせて調整）
	_cgDifficultyImg[0] = LoadGraph("res/easy.png");									// Easy
	_cgDifficultyImg[1] = LoadGraph("res/Normal.png");									// Normal
	_cgDifficultyEx[0] = LoadGraph("res/easymode.png");                                     // Easy 説明画像
	_cgDifficultyEx[1] = LoadGraph("res/nomalmode.png");                                   // Normal 説明画像
	// 初期状態は入力ロック無し
	_difficultyInputLock = 0;

	ColorFadeIn(20);													// 20フレームでフェードイン
}

//デストラクタ
SceneGameTitle::~SceneGameTitle()
{
	// SEカーソル音の解放
	if(_secursormove)					// SEカーソル音が存在するしたら
	{
		delete _secursormove;			// 解放
		_secursormove = nullptr;		// ポインタをnullptrに設定
	}
	// タイトル動画の解放
	if(_titlemovie != -1)				// タイトル動画が存在するしたら
	{
		DeleteGraph(_titlemovie);		// 解放
	}
	// フェードアウト動画の解放
	if(_fadeoutmovie != -1)			// フェードアウト動画が存在するしたら
	{
		DeleteGraph(_fadeoutmovie);		// 解放
	}
	DeleteGraph(_cgselect[0]);			// 選択カーソルの画像解放
	DeleteGraph(_cgselect[1]);			// 選択カーソルの画像解放
	DeleteGraph(_cgarrow);				// 選択カーソルの画像解放

	// 難易度画像の解放
	if(_cgDifficultyImg[0] != -1) DeleteGraph(_cgDifficultyImg[0]);
	if(_cgDifficultyImg[1] != -1) DeleteGraph(_cgDifficultyImg[1]);
}

//入力処理
void SceneGameTitle::Input()
{
	// 入力ロックが有ればカウントダウン（フレーム毎）
	if(_difficultyInputLock > 0)
	{
		--_difficultyInputLock;
	}

	// 難易度選択中なら上下で切替、Aで確定
	if(_choosingDifficulty)
	{
		int prev = static_cast<int>(_difficulty);
		if(gPad._trg & PAD_INPUT_UP || gPad._trg & PAD_INPUT_DOWN)
		{
			// トグルするだけ（上下どちらでも切替）
			_difficulty = (_difficulty == Difficulty::NORMAL) ? Difficulty::EASY : Difficulty::NORMAL;
			if(_secursormove) _secursormove->Play();
		}
		// 決定（ただし入力ロック中は無視）
		if(_difficultyInputLock == 0 && (gPad._trg & PAD_INPUT_1))
		{
			// グローバルに難易度を保存
			if(gGlobal) gGlobal->SetEasyMode(_difficulty == Difficulty::EASY);

			// 通常の開始処理（元の START 押下時の処理をここで実行）
			_usestart = true;										// 開始する
			_useselectcgbg = true;									// 選択画像を表示しない
			// タイトルムービーを止める
			if(_titlemovie != -1)									// タイトルムービーが存在したら
			{
				DeleteGraph(_titlemovie);							// タイトル動画を解放
				_titlemovie = -1;									// ハンドルを無効化
				_titlemoviestarted = false;							// タイトルムービーを開始しない
				_titlemovieended = true;							// タイトルムービーは終了する
			}

			// 音を止める
			if(_bgm)												//BGMが再生中かどうか？
			{
				_bgm->Stop();										// BGM停止
			}
			// ボイスを止める
			if(_oneshot)											// タイトルボイスが再生中かどうか？
			{
				_oneshot->Stop();									// タイトルボイス停止
			}

			_se->Play();											// 決定音再生

			// フェードムービー再生を開始
			if(_fadeoutmovie != -1 && !_fadeoutmoviestarted)		// フェードアウトムービーが再生されていなかったら
			{
				PlayMovieToGraph(_fadeoutmovie);					// フェードアウトムービー再生開始
				_fadeoutmoviestarted = true;						// フェードアウトムービー再生開始をする
				_fadeoutmovieended = false;							// フェードアウトムービー再生されているので終了しない
			}

			// 難易度選択を終了
			_choosingDifficulty = false;
		}
		return; // 選択中は他の入力を無視
	}

	// （以下、元の Input の処理をそのまま継続）
	// フェード中は選択移動を受け付けない
	if(_step == 0)														// フェード中は選択移動を受け付けない
	{
		int select = _select;
		// 上下キーで選択移動
		if(gPad._trg & PAD_INPUT_UP && _select > 0)						// 上キーが押されたら
		{
			_select--;													// 選択を一つ上に 
		}
		if(gPad._trg & PAD_INPUT_DOWN && _select < 1)					// 下キーが押されたら
		{
			_select++;													// 選択を一つ下に
		}
		// カーソル移動音再生
		if(_select != select && _secursormove)							// 選択が変わったら
		{
			_secursormove->Play();										// カーソル移動音再生
		}
	}

	// 決定ボタン処理
	if(gPad._trg & PAD_INPUT_1 && _step == 0)							// 決定ボタンが押されたら
	{
		// 選択肢に応じて処理を分岐
		switch(_select)
		{
		case 0:														// スタート
		{
			// 変更: 二重で難易度選択を開かないように既に開始処理が始まっているかを確認
			if(!_usestart)
			{
				// 直接フェードアウトへ行かず、まず難易度選択画面へ移行する
				_choosingDifficulty = true;
				_difficulty = Difficulty::EASY; // デフォルト選択
				if(_secursormove) _secursormove->Play();

				// ここで入力ロックを付与することで「Aを押して難易度選択を開いた直後の余分なトリガー」を防ぐ
				_difficultyInputLock = 10; // 例: 10フレームだけA押しを無視
			}
			break;
		}
		case 1:														// 終わり
		{
			DxLib_End();											// DXライブラリを終了する
			break;
		}
		}
	}
}

//処理
void SceneGameTitle::Process()
{
	// BGMを再生
	if(_bgm)																// BGMが存在するかどうか？
	{
		int vol = _bgm->GetVolume();										// BGMの音量を取得
		// 徐々に音量を上げる
		if(vol < 160)														// 音量が160未満なら
		{
			if(vol + 1 > 160)												// 音量が160を超える場合
			{
				_bgm->SetVolume(160);										// 音量を160に設定
			}
			else
			{
				_bgm->SetVolume(vol + 1);									// 音量を1上げる
			}
		}
	}

	// タイトルムービー再生開始
	if(_titlemovie != -1 && !_titlemovieended)								// タイトルムービーが存在し、かつ終了していない場合
	{
		int state = GetMovieStateToGraph(_titlemovie);						// タイトルムービーの再生状態を取得
		// ムービーが停止していたら再生開始
		if(!_titlemoviestarted)												// タイトルムービーが開始していなかったら
		{
			// 再生が停止していたら再生
			if(state == 0)													// ムービーが停止していたら
			{
				PlayMovieToGraph(_titlemovie);								// タイトルムービー再生開始
				_titlemoviestarted = true;									// タイトルムービー開始をする
			}
		}
		else
		{
			// 再生が停止したら終了
			if(state == 0)													// ムービーが停止していたら
			{
				_titlemovieended = true;									// タイトルムービーを終了する
				DeleteGraph(_titlemovie);									// タイトル動画を解放
				_titlemovie = -1;											// タイトル動画を無効化
				_useselectcgbg = true;										// 選択画像を表示しない
				_titlemoviestopcnt = 0;										// タイトルムービー終了後の待機カウントを初期化
			}
		}
	}

	// タイトルムービー終了後、かつユーザーが Start を押していない場合、少し待ってから Introduction に遷移
	if(!_usestart && _titlemovieended && _titlemovie == -1)				// ユーザーが Start を押していない場合、かつタイトルムービーが終了している場合
	{
		_titlemoviestopcnt++;												// タイトルムービー終了後の待機カウントを増やす
		// 一定フレーム数待ったら次のシーンへ
		if(_titlemoviestopcnt >= _waitframes)								// 一定フレーム数待ったら
		{
			SceneBase* scene = new SceneIntroDuction();						// 紹介動画へ
			ChangeScene(scene);												// シーン変更
			return;
		}
	}

	// フェードアウトムービーを終了
	if(_fadeoutmoviestarted && !_fadeoutmovieended)							// フェードアウトムービーが開始し、かつ終了していない場合
	{
		// フェードアウトムービーが存在しない場合は次のシーンへ
		if(_fadeoutmovie != -1)												// フェードアウトムービーが存在する場合
		{
			int state = GetMovieStateToGraph(_fadeoutmovie);				// フェードアウトムービーの再生状態を取得
			// 再生が停止したら終了
			if(state == 0)													// ムービーが停止していたら
			{
				_fadeoutmovieended = true;									// フェードアウトムービーを終了する
				DeleteGraph(_fadeoutmovie);									// フェードアウト動画を解放
				_fadeoutmovie = -1;											// フェードアウト動画を無効化
				_useselectcgbg = false;										// 選択画像を表示しない
				SceneBase* scene = new SceneGameOpeningScenario();			// オープニングシナリオへ
				ChangeScene(scene);											// シーン変更
				return;
			}
		}
	}

	// フェードアウトムービー再生開始後、かつフェードアウトムービーが終了したら次のシーンへ
	if(_step == 1)															// フェードアウトムービー再生開始後
	{
		// フェードアウトムービーが存在しない場合は次のシーンへ
		if(IsColorFade() == 0)												// フェードインアウトが終了したか
		{
			_useselectcgbg = false;											// 選択画像を表示しない
			SceneBase* scene = new SceneGameOpeningScenario();				// オープニングシナリオへ
			ChangeScene(scene);												// シーン変更
			return;
		}
	}

	// 選択アニメーション
	for(int i = 0; i < 2; ++i)
	{
		float target;
		// 選択されている項目は大きく、されていない項目は小さくする
		if(i == _select)													// 選択されている項目
		{
			target = _selscale;												// 1にする
		}
		else
		{
			target = 0.9f;													// 0.9にする
		}
		_itemscale[i] += (target - _itemscale[i]) * _lerp;					// 補間で拡大率を変更
	}
}

void SceneGameTitle::Draw()
{
	// フェードアウトムービーが再生されている場合は描画する
	if(_fadeoutmovie != -1 && _fadeoutmoviestarted)										// フェードアウトムービーが存在し、かつ再生されている場合
	{
		DrawGraph(0, 0, _fadeoutmovie, TRUE);												// フェードアウトムービー描画
	}
	else if(_titlemovie != -1)																// タイトルムービーが存在する場合は描画する
	{
		DrawGraph(0, 0, _titlemovie, TRUE);													// タイトルムービー描画
	}

	// 選択画像の描画（元コード）
	if(!_fadeoutmoviestarted)																// フェードアウトムービーが再生されていない場合
	{
		// 選択画像を表示するかどうか
		// 変更: 難易度選択中はメニュー（GameStart / Exit）を描画しない
		if(!_useselectcgbg && !_choosingDifficulty)											// 選択画像を表示する場合（かつ難易度選択中でない）
		{
			// 選択肢の描画
			for(int i = 0; i < 2; ++i)
			{
				int y = _base_y + i * _offset_y;											// 選択肢のY座標
				int w, h;
				GetGraphSize(_cgselect[i], &w, &h);											// 画像のサイズを取得

				float sc = _itemscale[i];													// 拡大率
				int drawW = static_cast<int>(w * sc);										// 描画サイズ(幅)
				int drawH = static_cast<int>(h * sc);										// 描画サイズ(高さ)

				int dx = _base_x + (w - drawW) / 2;											// 中心に描画
				int dy = y + (h - drawH) / 2;												// 中心に描画

				// 選択されている項目は明るく、されていない項目は暗くする
				if(i == _select)															// 選択されている項目
				{
					SetDrawBright(255, 255, 255);											// 明るくする
				}
				else
				{
					SetDrawBright(170, 170, 170);											// 暗くする
				}

				DrawExtendGraph(dx, dy, dx + drawW, dy + drawH, _cgselect[i], TRUE);		// 選択肢描画

				// 選択されている項目の左に矢印を描画
				if(i == _select)															// 選択されている項目
				{
					SetDrawBright(255, 255, 255);											// 明るくする
					DrawGraph(_base_x - 100, y + 20, _cgarrow, TRUE);						// 矢印描画
				}
			}
			SetDrawBright(255, 255, 255);													// 明るさを元に戻す
		}
	}

	// 追加描画: 難易度選択表示（画像）
	if(_choosingDifficulty)
	{
		const int x = 620;
		const int y = 680;
		// 画像が存在するなら画像で描画
		for(int i = 0; i < 2; ++i)
		{
			int img = _cgDifficultyImg[i];
			int img2 = _cgDifficultyEx[i];
			if(img == -1) continue;
			if(img2 == -1) continue;

			int w, h;
			GetGraphSize(img, &w, &h);

			// 揃え / 表示位置調整
			int drawX = x;
			int drawY = y + i * (h + 10);
			int drawX2 = x + 619;

			// 選択中は大きめに、非選択は少し暗くする
			if((i == 1 && _difficulty == Difficulty::NORMAL) || (i == 0 && _difficulty == Difficulty::EASY))
			{
				// 選択中
				SetDrawBright(255, 255, 255);
				DrawExtendGraph(drawX, drawY, drawX + w, drawY + h, img, TRUE);
				// 矢印を描く
				DrawGraph(drawX - 80, drawY + h / 2 - 16, _cgarrow, TRUE);
				DrawGraph(drawX2 , drawY, img2, TRUE);
			}
			else
			{
				// 非選択（少し暗く）
				SetDrawBright(180, 180, 180);
				DrawExtendGraph(drawX, drawY, drawX + w, drawY + h, img, TRUE);
			}
		}
		SetDrawBright(255, 255, 255);
	}
}