#define	_CRT_SECURE_NO_WARNINGS		// sprintf()を使うため
#include "DxLib.h"
#include "winmain.h"
#include "gamemain.h"
#include "mymath.h"
#include "mydraw.h"
#include "SceneGameMain.h"
#include "SceneGameOver.h"


int		SceneGameMain::CharaProcessGimmicks(int i) {
	int motChg = -1;

	switch (_gChara[i].type) {
	case CHARA_TYPE_GIMMICK_FLOOR:
	{	// 向いている方向に少しずつ進む

		// 横方向の移動
		int mx = 0;
		mx = _gChara[i].arrow * _gChara[i].param[CHPRM_GIMMICK_FLOOR_VX];
		_gChara[i].x += mx;

		if (mx != 0) {
			// 移動可能か？当たり判定。移動不可なら中で位置調整
			if (CheckCharaMove(i, mx, 0, 0) == 1) {
				// 当たったので方向反転
				_gChara[i].arrow *= -1;
			}
			// 左端に到達したか？
			if (_gChara[i].x <= _gChara[i].param[CHPRM_GIMMICK_FLOOR_MIN_X]) {
				_gChara[i].x = _gChara[i].param[CHPRM_GIMMICK_FLOOR_MIN_X];
				_gChara[i].arrow = 1;
			}
			// 右端に到達したか？
			if (_gChara[i].x >= _gChara[i].param[CHPRM_GIMMICK_FLOOR_MAX_X]) {
				_gChara[i].x = _gChara[i].param[CHPRM_GIMMICK_FLOOR_MAX_X];
				_gChara[i].arrow = -1;
			}
		}

		// 縦方向の移動
		int my = 0;
		my = _gChara[i].param[CHPRM_GIMMICK_FLOOR_ARROW_Y] * _gChara[i].param[CHPRM_GIMMICK_FLOOR_VY];
		_gChara[i].y += my;

		if (my != 0) {
			// 移動可能か？当たり判定。移動不可なら中で位置調整
			if (CheckCharaMove(i, 0, my, 0) == 1) {
				// 下に当たったので方向反転
				// ※ただし現状、下に移動中の床に当たった瞬間に、横に移動していると押し出されるバグがある
				if (my > 0) {
					_gChara[i].param[CHPRM_GIMMICK_FLOOR_ARROW_Y] = -1;
				}
			}
			// 上端に到達したか？
			if (_gChara[i].y <= _gChara[i].param[CHPRM_GIMMICK_FLOOR_MIN_Y]) {
				_gChara[i].y = _gChara[i].param[CHPRM_GIMMICK_FLOOR_MIN_Y];
				_gChara[i].param[CHPRM_GIMMICK_FLOOR_ARROW_Y] = 1;
			}
			// 下端に到達したか？
			if (_gChara[i].y >= _gChara[i].param[CHPRM_GIMMICK_FLOOR_MAX_Y]) {
				_gChara[i].y = _gChara[i].param[CHPRM_GIMMICK_FLOOR_MAX_Y];
				_gChara[i].param[CHPRM_GIMMICK_FLOOR_ARROW_Y] = -1;
			}
		}

		break;
	}
	}

	return motChg;
}

int		SceneGameMain::CharaDamageGimmicks(int i, int j) {
	int motChg = -1;

	return motChg;
}
