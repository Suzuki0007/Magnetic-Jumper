#pragma once
#include "sounditembase.h"

class SoundItemStream : public SoundItemBase
{
	typedef SoundItemBase  base;		// ベースクラスの別名
public:
	SoundItemStream() : base("", "") {}	// 既定のコンストラクタを追加
	SoundItemStream(std::string filename, std::string name) : base(filename, name) {}		// コンストラクタ
	virtual ~SoundItemStream() {} 															// デストラクタ
	virtual bool IsLoad() { return true; } 													// サウンドがロードされているか判定
protected:
	void StreamLoad();
	virtual void Update()override;
};