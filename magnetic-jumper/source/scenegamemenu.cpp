/*********************************************************************/
// * \file   scenegamemenu.cpp
// * \brief  メニュークラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#include "gamemain.h"
#include "scenegamemenu.h"
#include "scenegamemain.h"
#include <vector>
#include <string>

// コンストラクタ
SceneGameMenu::SceneGameMenu()
{
	_cgbg = LoadGraph("res/menu/Bg_Menu.png");											// 背景画像の読み込み
	_cgarrow = LoadGraph("res/arrow.png");												// 選択カーソルの画像読み込み
	_cgselect[0] = LoadGraph("res/menu/Restart.png");									// リスタートの画像読み込み
	_cgselect[1] = LoadGraph("res/menu/Return to Title.png");							// タイトルへ戻る画像読み込み
	_cgselect[2] = LoadGraph("res/menu/Chane_difficulty.png");										// モード選択（仮画像）
	_cgselect[3] = LoadGraph("res/menu/Menu_Howtoplay.png");								// HOWTO ボタン画像（メニュー内項目）

	_cghowtoplay_full = LoadGraph("res/menu/Howtoplay-menu.png");
	_cgpressa = LoadGraph("res/Pres_A.png");

	_select = 0;																		// 選択中の項目
	_selectgamemenu = GameMenu::NONE;													// 選択されたメニュー項目

	_isgamemenu = false;																// メニュー状態の初期化
	_showhowtodetails = false;															// HowTo 詳細表示フラグ初期化

	_se = new SoundItemSE("res/se/SE_AButton.mp3", "ボタン");					// 決定音
	_secursormove = new SoundItemSE("res/se/se_title_cursor.mp3", "cursor_move");		// カーソル移動音

	_itemscale[0] = 0.9f;																// メニュー項目のスケール
	_itemscale[1] = 0.9f;
	_itemscale[2] = 0.9f;
	_itemscale[3] = 0.9f;

	_selscale = 1.0f;																	//選択されているメニュー項目の拡大率
	_lerp = 0.20f;																		//メニュー項目の拡大率の補間係数

	_base_x = 610;																		// メニュー項目のX座標
	_base_y = 300;																		// メニュー項目のY座標
	_offset_y = 150;																	// メニュー項目の間隔
}

// デストラクタ
SceneGameMenu::~SceneGameMenu()
{
	// SEカーソル音の解放
	if(_secursormove)
	{
		delete _secursormove;
		_secursormove = nullptr;
	}
	// HowTo 画像解放
	DeleteGraph(_cghowtoplay_full);
	DeleteGraph(_cgpressa);

	DeleteGraph(_cgbg);
	DeleteGraph(_cgselect[0]);
	DeleteGraph(_cgselect[1]);
	DeleteGraph(_cgselect[2]);
	DeleteGraph(_cgselect[3]);		// 追加分解放
	DeleteGraph(_cgarrow);
}

// 入力処理
void SceneGameMenu::Input()
{
	// メニュー開閉ボタンが押された場合
	if(gPad._trg & PAD_INPUT_8)
	{
		// メニューが閉じている場合
		if(!_isgamemenu)
		{
			// メニューを開く
			_isgamemenu = true;
			_select = 0;
			if(_se) _se->Play();
		}
		else
		{
			// メニューを閉じる
			if(_se) _se->Play();
			_selectgamemenu = GameMenu::RESTART;
		}
	}
}

// 選択リセット
void SceneGameMenu::ResetSelect()
{
	_selectgamemenu = GameMenu::NONE;		// 選択リセット
	_showhowtodetails = false;
}


// 処理
void SceneGameMenu::Process()
{
	// どちらも表示していなければ処理しない
	if(!_isgamemenu && !_showhowtodetails)
	{
		return;
	}

	// まず、HowTo 詳細表示中なら PAD_INPUT_1 で閉じる処理のみ行う
	if(_showhowtodetails)
	{
		if(gPad._trg & PAD_INPUT_1)
		{
			_showhowtodetails = false;		// 詳細を閉じてメニューに戻る（メニューはそのまま表示）
			if(_se) _se->Play();
		}
		return; // 詳細表示中はメニュー操作を受け付けない
	}

	int select = _select;

	// メニュー操作
	if(gPad._trg & PAD_INPUT_UP && _select > 0)
	{
		_select--;
	}
	if(gPad._trg & PAD_INPUT_DOWN && _select < 3)
	{
		_select++;
	}
	// カーソル移動音再生
	if(_select != select && _secursormove)
	{
		_secursormove->Play();
	}

	if(gPad._trg & PAD_INPUT_1)									// 決定ボタンが押された場合
	{
		// HOWTO の場合は「詳細表示のトグル」を行う
		if(_select == 3)
		{
			_showhowtodetails = true;	// メニュー画像を隠して HowTo 詳細（2画像）表示へ
			if(_se) _se->Play();
			return;
		}

		// それ以外の項目は従来通り選択を決定
		if(_se) _se->Play();
		switch(_select)
		{
		case 0:
		{
			_selectgamemenu = GameMenu::RESTART;
			break;
		}
		case 1:
		{
			_selectgamemenu = GameMenu::TITLE;
			break;
		}
		case 2:
		{
			_selectgamemenu = GameMenu::MODE;
			break;
		}
		default:
		{
			_selectgamemenu = GameMenu::NONE;
			break;
		}
		}
	}

	// メニュー項目の拡大率を補間で変更
	for(int i = 0; i <= 3; ++i)
	{
		float target;
		if(i == _select)
		{
			target = _selscale;
		}
		else
		{
			target = 0.9f;
		}
		_itemscale[i] += (target - _itemscale[i]) * _lerp;
	}
}

// 描画
void SceneGameMenu::Draw()
{
	// 両方とも表示していなければ描画しない
	if(!_isgamemenu && !_showhowtodetails)
	{
		return;
	}

	// HowTo 詳細表示（2画像を (0,0) に配置）を優先
	if(_showhowtodetails)
	{
		// 指定どおり (0,0) に 2 画像を描画（重ねる）
		if(_cghowtoplay_full != -1) DrawGraph(0, 0, _cghowtoplay_full, TRUE);
		if(_cgpressa != -1) DrawGraph(0, 0, _cgpressa, TRUE);
		return;
	}

	// 通常メニュー描画
	DrawGraph(0, 0, _cgbg, TRUE);													// 背景描画

	// メニュー項目の描画（項目数 4）
	for(int i = 0; i <= 3; ++i)
	{
		int y = _base_y + i * _offset_y;											// メニュー項目のY座標
		int w, h;
		GetGraphSize(_cgselect[i], &w, &h);											// メニュー項目のサイズ取得

		float sc = _itemscale[i];													// メニュー項目のスケール
		int drawW = static_cast<int>(w * sc);										// 描画サイズ(幅)
		int drawH = static_cast<int>(h * sc);										// 描画サイズ(高さ)

		int dx = _base_x + (w - drawW) / 2;											// 描画位置(X座標)
		int dy = y + (h - drawH) / 2;												// 描画位置(Y座標)

		// 選択されている項目は明るく、されていない項目は暗く描画
		if(i == _select)
		{
			SetDrawBright(255, 255, 255);
		}
		else
		{
			SetDrawBright(170, 170, 170);
		}

		DrawExtendGraph(dx, dy, dx + drawW, dy + drawH, _cgselect[i], TRUE);

		// 選択されている項目の左に矢印を描画
		if(i == _select)
		{
			SetDrawBright(255, 255, 255);
			DrawGraph(_base_x - 100, y + 20, _cgarrow, TRUE);
		}
	}
	SetDrawBright(255, 255, 255);													// 明るさリセット
}