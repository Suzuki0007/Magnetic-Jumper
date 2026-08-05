/*********************************************************************/
// * \file   scenesound.h
// * \brief  サウンドの基底クラス
// *
// * \author 鈴木裕稀
// * \date   2025/8/5
 /*********************************************************************/

#pragma once
#include "scenebase.h"
#include "soundserver.h"
#include "sounditembgm.h"
#include "sounditemse.h"
#include "sounditemvoice.h"


class SceneSound :  public SceneBase
{
public:
	SceneSound();					// コンストラクタ
	virtual ~SceneSound();			// デストラクタ

	void Input() override;			// 入力処理
	void Process() override;		// 更新処理
	void Draw() override;			// 描画処理

private:
	void PrintSoundItem(int x, int y, SoundItemBase* snd);		// サウンドアイテムを描画する

protected:
	int _loadTimeMs;				// サウンドのロード時間
	int _asyncLoadBaseTimeMs;		// 非同期ロードのベース時間
	int _asyncLoadTimeMs;			// 非同期ロードの時間

	std::string _msg;			// メッセージ

	int _listCur;			// 選択リストカーソル位置
	int _listViewStart;		// リストの表示開始位置
	int _listViewNum;		// リストの表示数

	SoundItemBGM* _bgm;		// BGMアイテム
	SoundItemSE* _se;		// 効果音アイテム
	SoundItemVoice* _voice;	// ボイスアイテム

};

