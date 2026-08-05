#pragma once
#include "sounditemstream.h"

class SoundItemBGM : public SoundItemStream
{
		typedef SoundItemStream  base;													// ベースクラスの別名
public:
		
	SoundItemBGM();																		// デフォルトコンストラクタ
	virtual ~SoundItemBGM();															// デストラクタ

	SoundItemBGM(std::string filename, std::string name) : base(filename, name) {}		// コンストラクタ
	virtual TYPE GetType() override;													// サウンドのタイプをBGMに設定
	virtual void Play() override;														// サウンドを再生する

	void BGMItem();																		// BGMアイテム処理
};

