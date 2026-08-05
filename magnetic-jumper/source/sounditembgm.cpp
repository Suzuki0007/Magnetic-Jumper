#include "sounditembgm.h"
#include "soundserver.h"
#include "gamemain.h"

//コンストラクタ
SoundItemBGM::SoundItemBGM()
{
	BGMItem();
}

//デストラクタ
SoundItemBGM::~SoundItemBGM()
{
	// 何もしない
}

// サウンドのタイプをBGMに設定
SoundItemBase::TYPE SoundItemBGM::GetType()
{
	return TYPE::BGM;
}

// サウンドを再生する
void SoundItemBGM::Play()
{
	// BGMはループ再生するので、DX_PLAYTYPE_LOOPを指定する
	// BGMを再生する前にサウンドサーバーのBGMを停止
	if(_sndServer)							// サウンドサーバーが存在する場合
	{
		_sndServer->StopType(TYPE::BGM);	// サウンドサーバーのBGMを停止
	}
	
	StreamLoad();							// ストリーム再生のためにロード
	
	// サウンドハンドルが無効な場合はエラー
	if(IsPlay() == false)					// サウンドが再生中でない場合
	{
		PlayMem(DX_PLAYTYPE_LOOP);			// BGMをループ再生する
	}
}

// BGMアイテム処理
void SoundItemBGM::BGMItem()
{
	// 何もしない
}
