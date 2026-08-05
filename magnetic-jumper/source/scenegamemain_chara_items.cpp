#define	_CRT_SECURE_NO_WARNINGS		// sprintf()を使うため
#include "DxLib.h"
#include "winmain.h"
#include "gamemain.h"
#include "mymath.h"
#include "mydraw.h"
#include "SceneGameMain.h"
#include "SceneGameOver.h"


int		SceneGameMain::CharaProcessItems(int i) {
	int motChg = -1;
	return motChg;
}

int		SceneGameMain::CharaDamageItems(int i, int j) {
	int motChg = -1;
	
	// アイテムによって効果を変える
	switch (_gChara[i].type) {
	case CHARA_TYPE_ITEM_POINT_0:	// 青。ここをリスポーン位置に
		_gChara[j].respawn_x = _gChara[j].x;
		_gChara[j].respawn_y = _gChara[j].y;
		break;
	case CHARA_TYPE_ITEM_POINT_1:	// 緑。ジャンプさせられる
		_gChara[j].gravity = -25;
		break;
	case CHARA_TYPE_ITEM_POINT_2:	// 赤。ライフを増やす
		_gChara[j].hp += 1;
		break;
	case CHARA_TYPE_ITEM_POINT_3:	// 黄。スコアを加算
		_gameInfo.score += 100;
		break;
	}
	DeleteChara(i);

	return motChg;
}
