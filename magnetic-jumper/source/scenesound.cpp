/*********************************************************************/
// * \file   scenesound.cpp
// * \brief  サウンドの基底クラス
// *
// * \author 鈴木裕稀
// * \date   2025/8/6
 /*********************************************************************/


#include <DxLib.h>
#include "winmain.h"
#include "gamemain.h"
#include "SceneSound.h"
#include "sounditemoneshot.h"

// コンストラクタ
SceneSound::SceneSound()
{
	//非同期読み込み設定
	SetUseASyncLoadFlag(TRUE);			// 非同期ロードを有効にする

	int timems = GetNowCount();			// 現在の時間を取得
	_asyncLoadBaseTimeMs = timems;		// 非同期ロードの時間時間
	_asyncLoadTimeMs = 0;				// 非同期ロードの時間を初期化

	_bgm = new SoundItemBGM("", "");	// 空のファイル名と名前で初期化
	_bgm->BGMItem();					// BGMアイテムの初期化

	_se = new SoundItemSE("", "");		// 空のファイル名と名前で初期化
	_se->SEItem();						// 効果音アイテムの初期化

	_voice = new SoundItemVoice("", "");	// 空のファイル名と名前で初期化
	_voice->VoiceItem();				// ボイスアイテムの初期化

	//読み込み時間
	_loadTimeMs = GetNowCount() - timems; // 経過時間を計算

	//同期読み込み設定
	SetUseASyncLoadFlag(FALSE);			// 非同期読み込みを無効にする

	//選択リスト用
	_listCur = 0;				// 現在の選択リストのインデックス
	_listViewStart = 0;			// 選択リストの表示開始インデックス
	_listViewNum = 20;			// 選択リストの表示数
}

// コンストラクタ
SceneSound::~SceneSound()
{
	//サウンドデータを開放する(サウンドサーバーが解放してくれる)
}

// 初期化
void SceneSound::Input()
{
	//何もしない
}

// 更新
void SceneSound::Process()
{
	//非同期ロードは終わったか？
	if(GetASyncLoadNum() == 0)
	{
		//非同期ロードが終わった場合
		if(_asyncLoadTimeMs == 0)
		{
			//非同期ロードにかかった時間
			_asyncLoadTimeMs = GetNowCount() - _asyncLoadBaseTimeMs;	// 経過時間を計算
		}
	}

	//キー[A][S]を押していないか
	if((gPad._key & (PAD_INPUT_4 | PAD_INPUT_5)) == 0)
	{
		//カーソル選択
		size_t itemNum = gSndServer.GetVector().size(); // アイテムの数を取得
		if(gPad._trg & PAD_INPUT_UP) { _listCur--; }		// 上キーが押されたらカーソルを上に移動
		if(gPad._trg & PAD_INPUT_DOWN) { _listCur++; }		// 下キーが押されたらカーソルを下に移動
		if(gPad._trg & PAD_INPUT_LEFT)
		{
			_listCur -= _listViewNum;				// 左キーが押されたらカーソルを1ページ上に移動
			if(_listCur < 0) { _listCur = 0; }		// カーソルが0未満にならないようにする
		}
		if(gPad._trg & PAD_INPUT_RIGHT)
		{
			_listCur += _listViewNum;				// 右キーが押されたらカーソルを1ページ下に移動
			if(_listCur >= static_cast<int>(itemNum)) { _listCur = static_cast<int>(itemNum) - 1; } // カーソルがアイテム数を超えないようにする
		}
		_listCur = static_cast<int>((static_cast<size_t>(_listCur) + itemNum) % itemNum); // カーソルをアイテム数でループさせる
		//カーソル位置は表示内に入っているか？
		while(true)
		{
			if(_listCur < _listViewStart) { _listViewStart--; continue; }							// カーソルが表示開始位置より上にある場合、表示開始位置を上に移動
			if(_listCur >= _listViewStart + _listViewNum) { _listViewStart++; continue; }			// カーソルが表示終了位置より下にある場合、表示開始位置を下に移動
			break;																					// カーソル位置が表示範囲内にある場合はループを抜ける
		}
	}

	//カーソル位置のデータを取得
	SoundItemBase* sndItem = NULL;		// 選択されているサウンドアイテムのポインタ
	std::string sndItemName = "";		// 選択されているサウンドアイテムの名前
	int n = 0;							// 選択されているサウンドアイテムの初期化

	//サウンドサーバーのベクターをループして選択されているサウンドアイテムを取得
	for(auto&& e : gSndServer.GetVector())
	{
		// サウンドアイテムのインデックスを取得
		if(n == _listCur)
		{
			sndItem = e;				// 選択されているサウンドアイテムを取得
			sndItemName = e->Name();	// 選択されているサウンドアイテムの名前を取得
		}
		n++;							// インデックスをインクリメント
	}

	//キー[A][S]を押していないか
	if((gPad._key & (PAD_INPUT_4 | PAD_INPUT_5)) == 0)
	{
		//キー入力[z]でカーソル位置のデータ再生
		if(gPad._trg & PAD_INPUT_1)
		{
			// 選択されているサウンドアイテムが存在する場合
			if(sndItem && sndItem->IsLoad())
			{
				sndItem->Play();					// サウンドアイテムを再生
				_msg = sndItemName + " 再生";		// メッセージを設定
			}
			else									// サウンドアイテムが存在しない場合
			{
				_msg = sndItemName + "がまだロードされていない";		// メッセージを設定
			}
		}

		//キー入力[x]でカーソル位置のデータ停止
		if(gPad._trg & PAD_INPUT_2)
		{
			if(sndItem && sndItem->IsPlay())
			{
				sndItem->Stop();					// サウンドアイテムを停止
				_msg = sndItemName + " 停止";		// メッセージを設定
			}
		}

		//キー入力[c]でカーソル位置のデータをOneShot再生
		if(gPad._trg & PAD_INPUT_3)
		{
			if(sndItem)
			{
				//ファイル名を取り出す
				std::string filename = sndItem->GetFileName();		// 選択されているサウンドアイテムのファイル名を取得
				std::string name = sndItem->Name();					// 選択されているサウンドアイテムの名前を取得
				//OneShot再生としてサーバーに登録し、再生
				SoundItemOneShot* snd = new SoundItemOneShot(filename, name);		// OneShotサウンドアイテムを作成
				gSndServer.Add(snd);												// サウンドサーバーに追加
				snd->Play();														// OneShotサウンドアイテムを再生
			}
		}
	}
	else if(gPad._key & PAD_INPUT_4)
	{
		//キー入力[A]を押しながら上下左右でVolume/Panを変更
		//キー[X]で、Volume/Panリセット
		if(sndItem)
		{
			int vol = sndItem->GetVolume();			// 現在のボリュームを取得
			int pan = sndItem->GetPan();			// 現在のパンを取得

			if(gPad._trg & PAD_INPUT_2)
			{
				vol = 160;		// ボリュームを160にリセット
				pan = 0;		// パンを0にリセット
			}

			//volume
			if(gPad._key & PAD_INPUT_UP) { vol++; }			// 上キーが押されたらボリュームを上げる
			if(gPad._key & PAD_INPUT_DOWN) { vol--; }		// 下キーが押されたらボリュームを下げる
			if(vol < 0) { vol = 0; }						// ボリュームが0未満にならないようにする
			if(vol > 255) { vol = 255; }					// ボリュームが255を超えないようにする
			sndItem->SetVolume(vol);						// ボリュームを設定

			//pan
			if(gPad._key & PAD_INPUT_RIGHT) { pan++; }		// 右キーが押されたらパンを右に移動
			if(gPad._key & PAD_INPUT_LEFT) { pan--; }		// 左キーが押されたらパンを左に移動
			if(pan < -255) { pan = -255; }					// パンが-255未満にならないようにする
			if(pan > 255) { pan = 255; }					// パンが255を超えないようにする
			sndItem->SetPan(pan);							// パンを設定
		}
	}
	else if(gPad._key & PAD_INPUT_5)
	{
		//キー入力[S]を押しながら上下左右でVolume/Panを変更
		//キー[X]で、Volume/Panリセット
		if(sndItem)
		{
			int freq = sndItem->GetFrequency();	// 現在の周波数を取得

			if(freq > 0) //0の場合、まだ設定できない
			{
				if(gPad._trg & PAD_INPUT_2)
				{
					sndItem->ResetFrequency();			// 周波数をリセット
					freq = sndItem->GetFrequency();		// リセット後の周波数を再取得
				}

				int freqstep = 10;			// 周波数のステップ値

				if(gPad._key & PAD_INPUT_UP) { freq += freqstep; }			// 上キーが押されたら周波数を上げる
				if(gPad._key & PAD_INPUT_DOWN) { freq -= freqstep; }		// 下キーが押されたら周波数を下げる
				if(gPad._key & PAD_INPUT_RIGHT) { freq += freqstep * 10; }	// 右キーが押されたら周波数を10倍にする
				if(gPad._key & PAD_INPUT_LEFT) { freq -= freqstep * 10; }	// 左キーが押されたら周波数を10分の1にする
				if(freq < 1000) { freq = 1000; }							// 周波数が1000未満にならないようにする
				if(freq > 100000) { freq = 100000; }						// 周波数が100000を超えないようにする
				sndItem->SetFrequency(freq);								// 周波数を設定
			}
		}
	}
}


void SceneSound::PrintSoundItem(int x, int y, SoundItemBase* e)
{
	int isLoad = 0;		// インスタンスのロード状態
	int isPlay = 0;			// インスタンスの再生状態
	int isOnMemory = 0;		// インスタンスがメモリ上にあるかどうか

	if(e->IsLoad()) { isLoad = 1; }		// インスタンスがロードされているか
	if(e->IsPlay()) { isPlay = 1; }		// インスタンスが再生中か
	if(e->GetSoundHandle() != -1) { isOnMemory = 1; }	// インスタンスがメモリ上にあるか

	char strIsLoaded[][128] = { "(非同期ロード中", "" };	 // ロード状態の文字列
	char strIsPlay[][128] = { "", "(再生中)" };				 // 再生状態の文字列
	char strIsOnMemory[][128] = { "", "(オンメモリ" };		 // メモリ上の状態の文字列

	DrawFormatString(32, y, GetColor(255, 255, 255),
		"%s : vol=%d, pan=%d, freq=%d, %s %s%s%s"
		, e->Name().c_str()
		, e->GetVolume()
		, e->GetPan()
		, e->GetFrequency()
		, e->GetFileName().c_str()
		, strIsLoaded[isLoad]
		, strIsPlay[isPlay]
		, strIsOnMemory[isOnMemory]
	);
}

void SceneSound::Draw()
{
	int y = 0; // 描画位置の初期化
	int size = 16; // フォントサイズの初期化

	DrawFormatString(0, y, GetColor(255, 0, 0), "ロード登録時間(ms) : %d", _loadTimeMs); y += size; // ロード登録時間の表示
	DrawFormatString(0, y, GetColor(255, 0, 0), "非同期読み込み中ファイル数: %d", GetASyncLoadNum()); y += size; // 非同期読み込み中のファイル数の表示
	DrawFormatString(0, y, GetColor(255, 255, 255), "msg: %s", _msg.c_str()); y += size; // メッセージの表示

	//選択リスト　& カーソル表示
	y = 100; // 選択リストの初期位置

	int n = 0; // インデックスの初期化

	for(auto&& e : gSndServer.GetVector())
	{
		if(n >= _listViewStart && n < _listViewStart + _listViewNum)
		{
			if(n == _listCur)
			{
				DrawFormatString(8, y, GetColor(255, 255, 255), "→"); // カーソルの表示
			}
			PrintSoundItem(32, y, e); // サウンドアイテムの情報を表示
			y += size; // 次の行に移動
		}
		n++; // インデックスをインクリメント
	}

	//OneShotリスト表示
	y += size;// OneShotリストの表示位置を調整
	DrawFormatString(0, y, GetColor(255, 0, 0), "--- ONESHOT ---", _loadTimeMs); y += size; // OneShotリストのタイトル表示

	for(auto&& e : gSndServer.GetVector())
	{
		if(e->GetType() == SoundItemBase::TYPE::ONESHOT)
		{
			PrintSoundItem(32, y, e);		// OneShotサウンドアイテムの情報を表示
			y += size;						// 次の行に移動
		}
	}
}