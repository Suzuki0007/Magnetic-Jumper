#include "sounditemoneshot.h"
#include "soundserver.h"

// サウンドのタイプをONESHOTに設定
SoundItemBase::TYPE SoundItemOneShot::GetType()
{
	return TYPE::ONESHOT;				// サウンドのタイプをONESHOTに設定
}

// サウンドを再生する
void SoundItemOneShot::Play()
{
	StreamLoad();						// ストリーム再生のものをロードする
	PlayMem(DX_PLAYTYPE_BACK);			// サウンドをバックグラウンドで再生
}

// VOICEはループ再生しないので、DX_PLAYTYPE_BACKを指定する
void SoundItemOneShot::Update()
{
	int snd = _snd;						// 一時的にサウンドハンドルを保存
	base::Update();						// ベースクラスの更新処理を呼び出す

	// サウンドハンドルが変更されたか確認
	if(snd != -1 && _snd == -1)			// サウンドハンドルが変更された場合
	{
		//再生されていたがUnload()されている場合、自分を削除
		_sndServer->Del(this);			// サウンドサーバーから自分を削除
	}
}