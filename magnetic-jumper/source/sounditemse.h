#pragma once
#include "sounditemstatic.h"

class SoundItemSE : public SoundItemStatic
{
	typedef SoundItemStatic base;
public:
	SoundItemSE();																		// 既定のコンストラクタ
	virtual ~SoundItemSE();																// デストラクタ

	SoundItemSE(std::string filename, std::string name) :base(filename, name) {}		// コンストラクタ
	virtual TYPE GetType() override;													// サウンドのタイプを取得する
	virtual void Play() override;														// サウンドを再生する

	void SEItem();																		// 効果音アイテム用再生
};

