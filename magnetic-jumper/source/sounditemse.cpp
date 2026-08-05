#include "sounditemse.h"
#include "gamemain.h"

// コンストラクタ
SoundItemSE::SoundItemSE()
{
	SEItem();						// 効果音アイテム用再生
}

// デストラクタ
SoundItemSE::~SoundItemSE()
{
	// 何もしない
}

// サウンドのタイプを取得する
SoundItemSE::TYPE SoundItemSE::GetType()
{
	return TYPE::SE;				// 効果音タイプを返す
}

// サウンドを再生する
void SoundItemSE::Play()
{
    Stop();							// 再生前に停止
    PlayMem(DX_PLAYTYPE_BACK);		// サウンドをバックグラウンドで再生
}

// 効果音アイテム用再生
void SoundItemSE::SEItem()
{
	// 何もしない
}