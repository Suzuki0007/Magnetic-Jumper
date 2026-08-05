#pragma once
#include "scenegameUI.h"
#include "Player.h"

class Player;									// プレイヤークラスの前方宣言

namespace
{
	static constexpr auto LIFE_MAX = 6;			// 最大HP
}

class Life :  public SceneGameUI
{
public:
		explicit Life();						// コンストラクタ
		virtual ~Life();						// デストラクタ
		void Draw(Player* player) override;		// 描画

protected:
	int _cglife[6];								// ライフ画像の読み込み
	Player* _player;							// プレイヤークラス
};

