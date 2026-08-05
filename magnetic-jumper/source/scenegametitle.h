/*********************************************************************/
//* \file   scenegametitle.h
// * \brief  タイトルクラス
// *
 // * \author 鈴木裕稀
 // * \date   2025/7/30
 /*********************************************************************/

#pragma once
#include "scenebase.h"
#include "sounditembgm.h"
#include "sounditemse.h"   
#include <string>
#include <vector>

class SceneGameTitle : public SceneBase
{
public:
	enum class Select
	{
		START,									// スタート
		EXIT,									// 終わり
	};

	// 追加: 難易度
	enum class Difficulty
	{
		EASY,
		NORMAL,
	};

	explicit SceneGameTitle();					// コンストラクタ
	virtual ~SceneGameTitle();					// デストラクタ

	virtual void Input() override;				// 入力
	virtual void Process() override;			// 処理
	virtual void Draw() override;				// 描画

protected:
	int _titlemovie;							// 背景動画
	int _fadeoutmovie;							// フェードアウト動画
	int _cgselect[3];							// 選択カーソルの画像
	int _cgarrow;								// 選択カーソルの画像
	int _select;								// 選択されているステージ
	Select _stage;								// 現在のステージ
	std::vector<std::string> _stageItems;		// ステージ項目のリスト

	SoundItemSE* _secursormove;					// カーソル移動SE
	float _itemscale[2];						// メニュー項目の拡大率

	// タイトルムービー
	bool _titlemoviestarted;					// タイトルムービーの開始フラグ
	bool _titlemovieended;						// タイトルムービーの終了フラグ
	int _titlemoviestopcnt;						// タイトルムービー終了後の待機カウント

	bool _usestart;								// Start を押して開始したかどうか

	// フェードアウトムービー
	bool _fadeoutmoviestarted;					// フェードアウトムービーの開始フラグ
	bool _fadeoutmovieended;					// フェードアウトムービーの終了フラグ
	int _fadeoutmoviestopcnt;					// フェードアウトムービー終了後の待機カウント

	bool _useselectcgbg;						// 選択画像を表示するかどうか

	int _waitframes;							// 何フレーム待つか

	float _selscale;							// 選択されているメニュー項目の拡大率
	float _lerp;								// メニュー項目の拡大率の補間係数

	int _base_x;								// 選択肢のX座標
	int _base_y;								// 選択肢のY座標
	int _offset_y;								// 選択肢の間隔

	// 追加: 難易度選択中フラグ & 現在選択
	bool _choosingDifficulty;
	Difficulty _difficulty;
	int _cgDifficultyImg[2];					// 難易度選択画像
	int _cgDifficultyEx[2];						// 難易度選択説明画像
	int _difficultyInputLock;
};