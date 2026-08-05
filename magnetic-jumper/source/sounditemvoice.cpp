#include "sounditemvoice.h"
#include "gamemain.h"

// コンストラクタ
SoundItemVoice::SoundItemVoice()
{
	VoiceItem();							// ボイス用アイテム再生
}

// デストラクタ
SoundItemVoice::~SoundItemVoice()
{
	// 何もしない
}

// サウンドのタイプをVOICEに設定
SoundItemVoice::TYPE SoundItemVoice::GetType()
{
	return TYPE::VOICE;						// サウンドのタイプをVOICEに設定
}

// サウンドを再生する
void SoundItemVoice::Play()
{
	StreamLoad();							// ストリーム再生のものをロードする
	
	// 再生中でなければ再生する
	if(IsPlay() == false)					// サウンドが再生中でなければ
	{
		PlayMem(DX_PLAYTYPE_BACK);			// サウンドをバックグラウンドで再生
	}
}

// ボイス用アイテム再生
void SoundItemVoice::VoiceItem()
{
	// 何もしない
}
