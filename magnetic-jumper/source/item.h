#pragma once
#include "charabase.h"

class SceneGameMain;		//SceneGameMainクラスへの前方宣言

namespace
{
	static constexpr auto kAnimFrames = 60;
}

class Item : public CharaBase
{
public:
	Item(SceneGameMain* scene);							// コンストラクタ
	virtual~Item();										// デストラクタ
	virtual void Input()override;						// 入力
	virtual void Process()override;						// 計算処理
	virtual void Draw(MATRIX mView)override;            // 描画

	// アイテム取得時の処理
	void OnPicked(bool playSE = true);					// アイテム取得時の処理
	bool IsActive() const { return _hp > 0; }			// アイテムが有効かどうか

protected:
	int _respawnTimer;									// 残り復活カウント
	int _respawnDelay;									// 復活までのフレーム(初期値60)
	int _cgItem[kAnimFrames];							// アイテム画像
	int _animFrame;										// アニメーションの現在のフレーム
	int _animWait;										// 何フレームごとに切り替えるか
	int _animCnt;										// アニメーションのカウンタ
	SoundItemSE* _itemse;								// アイテムの効果音
	SceneGameMain* _scenegamemain;						// SceneGameMainへのポインタ
};