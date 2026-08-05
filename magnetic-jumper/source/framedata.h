#pragma once

// 当たり判定構造体
struct CHARA_HITRECT
{
	int		type;								// 当たり判定の種類
	int		hx, hy, hw, hh;						// 基点からの判定矩形
};

//当たり判定種類
constexpr int PLAYER_HITRECT_TYPE_NONE   = 0;	//当たり判定なし
constexpr int PLAYER_HITRECT_TYPE_ATTACK = 1;	//攻撃判定
constexpr int PLAYER_HITRECT_TYPE_DAMAGE = 2;	//ダメージ判定
constexpr int ENEMY_HITRECT_TYPE_DAMAGE  = 3;	//ダメージ判定
constexpr int ENEMY_HITRECT_TYPE_ATTACK  = 4;	//攻撃判定

#define	CHARA_HITRECT_NUM	4					// 1フレーム内にある当たり判定の最大数

// キャラクタフレーム構造体
// 1枚のフレームに関する設定
struct CHARA_FRAME 
{
	int		frameId;							// フレームID。固有の番号を振る
	int		cgId;								// 使用画像番号
	int		cx, cy;								// 画像の基点。足下を指定
	int		w, h;								// 画像サイズ
	CHARA_HITRECT	hit[CHARA_HITRECT_NUM];		// 当たり判定矩形
};

extern struct CHARA_FRAME tblFrame[];			// キャラクタフレームデータテーブル
