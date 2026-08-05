#include "sounditemstream.h"

void SoundItemStream::StreamLoad()
{
    if(_snd == -1)
    {
        SetCreateSoundDataType(DX_SOUNDDATATYPE_FILE); // ファイルからロードする
        _snd = LoadSoundMem(_filename.c_str());        // サウンドをロードする
        if(_frequency == 0)
        {
            _frequency = GetFrequencySoundMem(_snd);   // サウンドの周波数を取得する
        }
    }
}

void SoundItemStream::Update()
{
    if(_snd != -1)
    {
        if(IsPlay() == false)
        {
            Unload(); //ストリーム再生のものは、再生していなかったらメモリからアンロードする
        }
    }
}