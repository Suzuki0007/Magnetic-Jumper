/*********************************************************************/
// * \file   soundserver.cpp
// * \brief  サウンドサーバーのベースクラス
// *
// * \author 鈴木裕稀
// * \date   2025/8/5
 /*********************************************************************/


#include <DxLib.h>
#include "soundserver.h"

// コンストラクタ
SoundServer::SoundServer()
{
	_isUpdate = false;			// 更新フラグを初期化
}

// デストラクタ
SoundServer::~SoundServer()
{
	Clear();			// サウンドサーバーをクリア
}

// サウンドサーバーをクリアする
void SoundServer::Clear()
{
	// サウンドのリストをループして、各サウンドアイテムを削除
	for(auto&& e : _v)
	{
		delete e;		// サウンドアイテムを削除
	}

	_v.clear();		// サウンドのリストをクリア
}

// サウンドを追加する
void SoundServer::Add(SoundItemBase* snd)
{
	Del(snd);							// 既に同じ名前のサウンドが存在する場合は削除
	_v.push_back(snd);					// サウンドをリストに追加
	snd->SetSoundServer(this);			// サウンドサーバーを設定
}

// サウンドを削除する
bool SoundServer::Del(SoundItemBase* snd)
{
	// 既に登録されているものは削除
	for(auto ite = _v.begin(); ite != _v.end(); ite++)
	{
		// サウンドアイテムが一致したか？
		if((*ite) == snd)		// サウンドアイテムが一致する場合
		{
			// サウンドアイテムがロードされているか確認
			if(_isUpdate == false)	//サウンドアイテムがロードされている場合
			{
				delete (*ite);		// サウンドアイテムを削除
				_v.erase(ite);		// リストから削除
			}
			else //サウンドアイテムがロードしていない場合
			{
				(*ite)->SetDead(true);		// サウンドアイテムを削除予約
			}
			return true;		// 削除成功
		}

	}
	return false;		// 削除失敗
}

// サウンドを取得する
SoundItemBase* SoundServer::Get(std::string name)
{
	// サウンドのリストをループして、名前が一致するサウンドアイテムを探す
	for(auto ite = _v.begin(); ite != _v.end(); ite++)
	{
		if((*ite)->Name() == name)		// サウンドアイテムの名前が一致する場合
		{
			return (*ite);				// サウンドアイテムを返す
		}
	}
	return NULL;			// 一致するサウンドアイテムが見つからない場合はNULLを返す
}

// 指定のタイプのサウンドを停止する
void SoundServer::StopType(SoundItemBase::TYPE type)
{
	// サウンドのリストをループして、指定のタイプのサウンドアイテムを探す
	for(auto&& e : _v)
	{
		if(e->GetType() == type)	// サウンドアイテムのタイプが一致する場合
		{
			e->Stop();				// サウンドを停止する
		}
	}
}

// サウンドの更新処理
void SoundServer::Update()
{
	_isUpdate = true;		// 更新フラグを設定

	// サウンドのリストをループして、各サウンドアイテムの更新処理を行う
	for(auto&& e : _v)
	{
		e->Update();		// サウンドアイテムの更新処理を呼び出す
	}

	_isUpdate = false;		// 更新フラグをクリア

	// 削除予約されたものを削除
	for(auto ite = _v.begin(); ite != _v.end();)
	{
		// サウンドアイテムが削除予約されているか確認
		if((*ite)->IsDead())		// サウンドアイテムが削除予約されている場合
		{
			delete (*ite);				// サウンドアイテムを削除
			ite = _v.erase(ite);		// リストから削除し、イテレータを更新
		}
		else						// サウンドアイテムが削除予約されていない場合
		{
			ite++;						// イテレータを次に進める
		}
	}
}