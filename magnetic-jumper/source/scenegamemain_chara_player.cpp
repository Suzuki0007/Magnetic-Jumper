#define	_CRT_SECURE_NO_WARNINGS		// sprintf()を使うため
#include "DxLib.h"
#include "winmain.h"
#include "gamemain.h"
#include "mymath.h"
#include "mydraw.h"
#include "SceneGameMain.h"
#include "SceneGameOver.h"


//int		SceneGameMain::CharaProcessPlayer(int i) {
//	int motChg = -1;
//
//	//// 使うキー操作
//	//int padNo = 0;
//	//switch (_gChara[i].type) {
//	//case CHARA_TYPE_PLAYER1:
//	//	padNo = 0;
//	//	break;
//	//case CHARA_TYPE_PLAYER2:
//	//	padNo = 1;
//	//	break;
//	//}
//
//
//	int useLRMove = 0;	// キーの左右移動をするなら1
//	int moveSpeed = 8;	// プレイヤーの移動速度
//
//	// 現在のモーションによって操作を分ける
//	switch (_gChara[i].motId) {
//	case MOTION_R_STAND:
//	case MOTION_L_STAND:
//	case MOTION_R_RUN:
//	case MOTION_L_RUN:
//	{	// 立ち/歩き
//		// 何も入力が無ければ立ち
//		if (_gChara[i].arrow < 0) {
//			motChg = MOTION_L_STAND;
//		}
//		else {
//			motChg = MOTION_R_STAND;
//		}
//
//		// 入力によって操作
//		useLRMove = 1;
//		// 左右でモーションだけ切り替える
//		if (gPad._key & PAD_INPUT_LEFT) {
//			motChg = MOTION_L_RUN;
//			_gChara[i].arrow = -1;
//		}
//		if (gPad._key & PAD_INPUT_RIGHT) {
//			motChg = MOTION_R_RUN;
//			_gChara[i].arrow = 1;
//		}
//
//		if (gPad._m[padNo]._trg & PAD_INPUT_A) {
//			// 攻撃
//			if (_gChara[i].arrow < 0) {
//				motChg = MOTION_L_ATTACK;
//			}
//			else {
//				motChg = MOTION_R_ATTACK;
//			}
//		}
//
//		// キー入力でジャンプ
//		if (gPad._m[padNo]._trg & PAD_INPUT_B)
//		{	// ジャンプ（トリガ時のみ）
//			// 床に立っているときのみ有効。床フラグで判断
//			if (_gChara[i].stand == 1)
//			{	// 重力値にマイナス値を入れる（これでジャンプする）
//				_gChara[i].gravity = -24;
//				if (_gChara[i].arrow < 0) {
//					motChg = MOTION_L_JUMP_UP;
//				}
//				else {
//					motChg = MOTION_R_JUMP_UP;
//				}
//			}
//		}
//		// 下降しはじめたか？
//		if (_gChara[i].gravity > 0) {
//			if (_gChara[i].arrow < 0) {
//				motChg = MOTION_L_JUMP_DOWN;
//			}
//			else {
//				motChg = MOTION_R_JUMP_DOWN;
//			}
//		}
//
//		break;
//	}
//	case MOTION_L_ATTACK:
//	case MOTION_R_ATTACK:
//	{	// 攻撃中
//		if (_gChara[i].stand == 0) {	// 空中か？
//			// 入力によって操作
//			useLRMove = 1;
//			moveSpeed /= 2;		// ただし速度は半分
//		}
//		break;
//	}
//	case MOTION_L_DAMAGE:
//	case MOTION_R_DAMAGE:
//	{	// ダメージ中
//		// 特に何もしない
//		break;
//	}
//	case MOTION_L_JUMP_UP:
//	case MOTION_R_JUMP_UP:
//	{	// ジャンプ上昇中
//		// 入力によって操作
//		useLRMove = 1;
//		// 下降しはじめたか？
//		if (_gChara[i].gravity >= 0) {
//			if (_gChara[i].arrow < 0) {
//				motChg = MOTION_L_JUMP_DOWN;
//			}
//			else {
//				motChg = MOTION_R_JUMP_DOWN;
//			}
//		}
//
//		if (gPad._m[padNo]._trg & PAD_INPUT_A) {
//			// 攻撃
//			if (_gChara[i].arrow < 0) {
//				motChg = MOTION_L_ATTACK;
//			}
//			else {
//				motChg = MOTION_R_ATTACK;
//			}
//		}
//		break;
//	}
//	case MOTION_L_JUMP_DOWN:
//	case MOTION_R_JUMP_DOWN:
//	{	// ジャンプ下降中
//		// 入力によって操作
//		useLRMove = 1;
//		// 着地したか？
//		if (_gChara[i].stand != 0) {
//			if (_gChara[i].arrow < 0) {
//				motChg = MOTION_L_STAND;
//			}
//			else {
//				motChg = MOTION_R_STAND;
//			}
//		}
//
//		if (gPad._m[padNo]._trg & PAD_INPUT_A) {
//			// 攻撃
//			if (_gChara[i].arrow < 0) {
//				motChg = MOTION_L_ATTACK;
//			}
//			else {
//				motChg = MOTION_R_ATTACK;
//			}
//		}
//		break;
//	}
//	}
//
//	// 入力によって操作
//	if (useLRMove != 0) {
//		int mx = 0;
//		if (gPad._m[padNo]._key & PAD_INPUT_LEFT) {
//			mx = -moveSpeed;
//		}
//		if (gPad._m[padNo]._key & PAD_INPUT_RIGHT) {
//			mx = moveSpeed;
//		}
//		_gChara[i].x += mx;
//
//		// 坂を登るために、横移動中は足下のコリジョンを一部削る
//		int backup_hh = _gChara[i].hh;
//		_gChara[i].hh -= 4;
//
//		// 移動可能か？当たり判定。移動不可なら中で位置調整
//		CheckCharaMove(i, mx, 0);
//
//		// 削ったコリジョンを元に戻す
//		_gChara[i].hh = backup_hh;
//
//	}
//
//	return motChg;
//}

//int		SceneGameMain::CharaDamagePlayer(int i, int j) {
//	int motChg = -1;
//	if (_gChara[i].arrow < 0) { motChg = MOTION_L_DAMAGE; }
//	else { motChg = MOTION_R_DAMAGE; }
//
//	// ダメージSE
//	PlaySoundMem(_se[SE_DAMAGE], DX_PLAYTYPE_BACK, TRUE);
//
//	return motChg;
//}
