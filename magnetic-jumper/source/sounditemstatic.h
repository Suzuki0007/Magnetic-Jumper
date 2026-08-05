#pragma once
#include "sounditembase.h"


class SoundItemStatic : public SoundItemBase
{
	typedef SoundItemBase  base;			// ベースクラスの別名
public:
	SoundItemStatic() : base("", "") {}	// 既定のコンストラクタを追加
	SoundItemStatic(std::string filename, std::string name) : base(filename, name)
	{
		SetCreateSoundDataType(DX_SOUNDDATATYPE_MEMNOPRESS);		// メモリ上のデータを使用する
		_snd = LoadSoundMem(_filename.c_str());						// サウンドをロードする
		if(_frequency == 0)
		{
			_frequency = GetFrequencySoundMem(_snd);				// サウンドの周波数を取得する
		}
	}

	virtual ~SoundItemStatic();									// デストラクタ
};

