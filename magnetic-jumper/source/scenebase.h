#pragma once
#include "sounditembgm.h"
#include "sounditemoneshot.h"
#include "sounditemse.h"

class SceneBase
{
public:
	explicit SceneBase();			// コンストラクタ
	virtual ~SceneBase();			// デストラクタ

	virtual void	Input();		// 入力
	virtual void	Process();		// 処理
	virtual void	Draw();			// 描画

	// 追加: 難易度フラグのアクセス
	void SetEasyMode(bool v) { _easymode = v; }
	bool IsEasyMode() const { return _easymode; }

protected:
	SoundItemBGM* _bgm;				// BGM
	SoundItemOneShot* _oneshot;		// ボイス
	SoundItemSE* _se;				// SE
	bool _soundplay;				// BGM再生フラグ
	int _pageno;					// 現在のページ番号
	int _step;						// 初期化ステップ
	int _stepcnt;					// 初期化ステップカウント
	int _stageno;					// ステージ番号
	bool _skip;						// シナリオスキップフラグ
	int _stopcnt;					// 処理停止用カウンタ
	int _enddelay;					// エンドロールの遅延
	bool _modeselect;				// 難易度選択
	bool _easymode;					// イージーモード
};

