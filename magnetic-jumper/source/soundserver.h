/*********************************************************************/
// * \file   soundserver.h
// * \brief  サウンドサーバークラス
// *
// * \author 鈴木裕稀
// * \date   2025/8/5
 /*********************************************************************/

#pragma once
#include "sounditembase.h"
#include <string>
#include <vector>

class SoundServer
{
public:
	SoundServer();					// コンストラクタ
	virtual ~SoundServer();			// デストラクタ

	void Clear();								// サウンドサーバーをクリアする
	void Add(SoundItemBase* snd);				// サウンドを追加する
	bool Del(SoundItemBase* snd);				// サウンドを削除する
	SoundItemBase* Get(std::string name);		// サウンドを取得する

	std::vector<SoundItemBase*>& GetVector() { return _v; }			// サウンドのリストを取得する

	void StopType(SoundItemBase::TYPE type);	// 指定のタイプのサウンドを停止する

	void Update();								// サウンドの更新処理

protected:
	std::vector<SoundItemBase*> _v;			// サウンドのリスト
	bool _isUpdate;							// 更新フラグ
};

