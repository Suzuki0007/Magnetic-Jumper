#pragma once
#include "sounditemstream.h"

class SoundItemVoice : public SoundItemStream
{
	typedef SoundItemStream base;															// ベースクラスの別名
public:
	SoundItemVoice();																		// 既定のコンストラクタ
	virtual ~SoundItemVoice();																// デストラクタ

	SoundItemVoice(std::string filename, std::string name) : base(filename, name) {}		// コンストラクタ
	virtual TYPE GetType() override;														// サウンドのタイプをVOICEに設定
	virtual void Play() override;															// サウンドを再生する

	void VoiceItem();																		// ボイス用アイテム再生
};

