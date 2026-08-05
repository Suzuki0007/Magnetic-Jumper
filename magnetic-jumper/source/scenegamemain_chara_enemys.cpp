#define	_CRT_SECURE_NO_WARNINGS		// sprintf()を使うため
#include "DxLib.h"
#include "winmain.h"
#include "gamemain.h"
#include "mymath.h"
#include "mydraw.h"
#include "SceneGameMain.h"
#include "SceneGameOver.h"


int		SceneGameMain::CharaProcessEnemys(int i) {
	int motChg = -1;

	switch (_gChara[i].type) {
	case CHARA_TYPE_ENEMY_1:
	{	// 向いている方向に少しずつ進む
		int mx = 0;
		int speed = 2;
		mx = _gChara[i].arrow * speed;

		_gChara[i].x += mx;

		// 坂を登るために、横移動中は足下のコリジョンを一部削る
		int backup_hh = _gChara[i].hh;
		_gChara[i].hh -= 4;

		// 移動可能か？当たり判定。移動不可なら中で位置調整
		if (CheckCharaMove(i, mx, 0) == 1) {
			// 当たったので方向反転
			_gChara[i].arrow *= -1;
			if (_gChara[i].arrow < 0) { motChg = MOTION_ENEMY1_L_RUN; }
			else { motChg = MOTION_ENEMY1_R_RUN; }
		}

		// 削ったコリジョンを元に戻す
		_gChara[i].hh = backup_hh;

		break;
	}
	}

	return motChg;
}

int		SceneGameMain::CharaDamageEnemys(int i, int j) {
	int motChg = -1;
	switch (_gChara[i].type) {
	case CHARA_TYPE_ENEMY_1:
		if (_gChara[i].arrow < 0) { motChg = MOTION_ENEMY1_L_DAMAGE; }
		else { motChg = MOTION_ENEMY1_R_DAMAGE; }
		break;
	case CHARA_TYPE_ENEMY_2:
		if (_gChara[i].arrow < 0) { motChg = MOTION_ENEMY2_L_DAMAGE; }
		else { motChg = MOTION_ENEMY2_R_DAMAGE; }
		break;
	case CHARA_TYPE_ENEMY_3:
		if (_gChara[i].arrow < 0) { motChg = MOTION_ENEMY3_L_DAMAGE; }
		else { motChg = MOTION_ENEMY3_R_DAMAGE; }
		break;
	case CHARA_TYPE_ENEMY_4:
		if (_gChara[i].arrow < 0) { motChg = MOTION_ENEMY4_L_DAMAGE; }
		else { motChg = MOTION_ENEMY4_R_DAMAGE; }
		break;
	case CHARA_TYPE_ENEMY_5:
		if (_gChara[i].arrow < 0) { motChg = MOTION_ENEMY5_L_DAMAGE; }
		else { motChg = MOTION_ENEMY5_R_DAMAGE; }
		break;
	case CHARA_TYPE_ENEMY_6:
		if (_gChara[i].arrow < 0) { motChg = MOTION_ENEMY6_L_DAMAGE; }
		else { motChg = MOTION_ENEMY6_R_DAMAGE; }
		break;
	}

	// ダメージSE
	PlaySoundMem(_se[SE_DAMAGE], DX_PLAYTYPE_BACK, TRUE);

	return motChg;
}
