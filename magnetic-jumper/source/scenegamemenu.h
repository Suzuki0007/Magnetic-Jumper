/*********************************************************************/
//* \file   scenegamemenu.h
// * \brief  メニュークラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#pragma once
#include "scenebase.h"
#include "sounditemse.h"

class SceneGameMenu : public SceneBase
{
public:

	enum class GameMenu
	{
		NONE,															// 何も選択されていない
		RESTART,														// ゲーム再開
		TITLE,															// タイトルへ戻る
		MODE,															//モード選択へ
		HOWTO,															//遊び方へ
	};


	explicit SceneGameMenu();											// コンストラクタ
	virtual ~SceneGameMenu();											// デストラクタ

	virtual void Input() override;										// 入力
	virtual void Process() override;									// 処理
	virtual void Draw() override;										// 描画

	bool IsGameMenu() const { return _isgamemenu; }						// メニュー状態かどうかを返す
	void SetGameMenu(bool isMenu) { _isgamemenu = isMenu; }				// メニュー状態を設定する

	GameMenu GetSelectGemeMenu() const { return _selectgamemenu; }		// 選択されたメニュー項目を取得
	void ResetSelect();													//選択をリセット

protected:
	bool _isgamemenu;													// メニュー状態かどうか
	GameMenu _selectgamemenu;											// 選択されたメニュー項目

	int _cgbg;															// 背景画像
	int _cgselect[4];													// 選択項目の画像（配列サイズを4に拡張）
	int _cgarrow;														// 選択カーソルの画像

	// HowTo 関連画像
	int _cghowtoplay_full;												// HowTo の大画像（表示時に (0,0) に描画）
	int _cgpressa;														// Press A の画像（(0,0) に描画）

	int _select;														// どれが選択されているか
	float _itemscale[4];												// メニュー項目のスケール（4要素）


	float _selscale;													// 選択されているメニュー項目の拡大率
	float _lerp;														// メニュー項目の拡大率の補間係数

	int _base_x;														// メニュー項目のX座標
	int _base_y;														// メニュー項目のY座標
	int _offset_y;														// メニュー項目の間隔

	bool _showhowtodetails;												// HowTo 詳細（2画像）を表示中かどうか

	SoundItemSE* _secursormove;											// カーソル移動SE
};