#pragma once
#include "sounditemstream.h"

class SoundItemOneShot : public SoundItemStream
{
		typedef SoundItemStream  base;															// ベースクラスの別名
public:
		SoundItemOneShot(std::string filename, std::string name) : base(filename, name) {}		// コンストラクタ
		virtual TYPE GetType() override; 														// サウンドのタイプをONESHOTに設定
		virtual void Play() override;															// サウンドを再生する
		virtual void Update() override;															// サウンドの更新処理
};

