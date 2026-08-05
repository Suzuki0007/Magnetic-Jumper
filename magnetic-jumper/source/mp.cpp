#include "mp.h"
#include "player.h"

//コンストラクタ
Mp::Mp() 
{
	_cgMP[0] = LoadGraph("res/MP/MP0.png");//MP初期値
	_cgMP[1] = LoadGraph("res/MP/MP1.png");//MP1
	_cgMP[2] = LoadGraph("res/MP/MP2.png");//MP2
	_cgMP[3] = LoadGraph("res/MP/MP3.png");//MP3
	_cgMP[4] = LoadGraph("res/MP/MP4.png");//MP4
	_cgMP[5] = LoadGraph("res/MP/MP5.png");//MP5

	_pos = VGet(102, 740, 0);//MPの座標
}

//デストラクタ
Mp::~Mp() 
{
	for(int i = 0; i < MP_MAX; i++)
	{
		DeleteGraph(_cgMP[i]);//MP画像削除
	}
}

//描画
void Mp::Draw(Player* player) 
{
	switch(player->GetMP())//プレイヤーのMPに応じて
	{
		case 0:
		{
			DrawGraph(_pos.x, _pos.y, _cgMP[0], TRUE);//ライフ描画
			break;
		}
		case 1:
		{
			DrawGraph(_pos.x, _pos.y, _cgMP[1], TRUE);//ライフ描画
			break;
		}
		case 2:
		{
			DrawGraph(_pos.x, _pos.y, _cgMP[2], TRUE);//ライフ描画
			break;
		}
		case 3:
		{
			DrawGraph(_pos.x, _pos.y, _cgMP[3], TRUE);//ライフ描画
			break;
		}
		case 4:
		{
			DrawGraph(_pos.x, _pos.y, _cgMP[4], TRUE);//ライフ描画
			break;
		}
		case 5:
		{
			DrawGraph(_pos.x, _pos.y, _cgMP[5], TRUE);//ライフ描画
			break;
		}
	}
}