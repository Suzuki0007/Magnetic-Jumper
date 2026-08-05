#include "life.h"

//コンストラクタ
Life::Life() : SceneGameUI(), _player(nullptr)
{
	_pos = VGet(377, 0, 0);									// 座標
	_cglife[0] = LoadGraph("res/HP_Green/HP0x.png");		// ライフ0
	_cglife[1] = LoadGraph("res/HP_Green/HP1x.png");		// ライフ1
	_cglife[2] = LoadGraph("res/HP_Green/HP2x.png");		// ライフ2
	_cglife[3] = LoadGraph("res/HP_Green/HP3x.png");		// ライフ3
}

//デストラクタ
Life::~Life()
{
	// ライフ画像削除
	for(int i = 0; i < LIFE_MAX; i++)
	{
		DeleteGraph(_cglife[i]);		// ライフ画像削除
	}
}

//描画
void Life::Draw(Player* player)
{
	switch(player->GetHP())																		// プレイヤーのライフに応じて
	{
		case 0:
		{
			_pos.x = 377;																		// X座標
			_pos.y = 0;																			// Y座標
			DrawGraph(static_cast<int>(_pos.x), static_cast<int>(_pos.y), _cglife[0], TRUE);	// ライフ0描画
			break;
		}
		case 1:
		{
			_pos.x = 377;																		// X座標
			_pos.y = 0;																			// Y座標
			DrawGraph(static_cast<int>(_pos.x), static_cast<int>(_pos.y), _cglife[1], TRUE);	// ライフ1描画
			break;
		}
		case 2:
		{
			_pos.x = 377;																		// X座標
			_pos.y = 0;																			// Y座標
			DrawGraph(static_cast<int>(_pos.x), static_cast<int>(_pos.y), _cglife[2], TRUE);	// ライフ2描画
			break;
		}
		case 3:
		{
			_pos.x = 377;																		// X座標
			_pos.y = 0;																			// Y座標
			DrawGraph(static_cast<int>(_pos.x), static_cast<int>(_pos.y), _cglife[3], TRUE);	// ライフ3描画
			break;
		}
	}
}
