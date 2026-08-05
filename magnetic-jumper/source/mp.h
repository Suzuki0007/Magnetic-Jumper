#pragma once
#include "scenegameUI.h"
#include <DxLib.h>

class Player; // プレイヤークラスへの前方宣言

namespace
{
	static constexpr auto MP_MAX = 6; // 最大MP
}


class Mp : public SceneGameUI
{
public:
	Mp();//コンストラクタ
	virtual ~Mp();//デストラクタ
	void Draw(Player* player) override;//描画

protected:
	int _cgMP[6];
};

