#pragma once

// キャラクタ動作テーブル
struct CHARA_MOTION_ITEM
{
	int		frameId;										// 表示したいフレームID
	int		frameCnt;										// 何フレーム表示するか
	int		mx, my;											// 表示中、1フレームあたり移動する値
};

// １モーションあたり、モーションアイテムをいくつまで書けるか
#define	CHARA_MOTION_ITEM_MAX	200							// モーションアイテム数最大値

// モーションアイテム用コマンド。frameId に指定して使う。frameIdと重複してはいけない
// コマンドはフレーム終了時に処理されるため、最初のフレームには指定できない仕様
#define	CHARA_MOTION_CMD_LOOP				 1				// モーションをループする(frameCntにモーションindex指定)
#define	CHARA_MOTION_CMD_MOTION				 2				// 別のモーションへ(frameCntにモーション番号指定)
#define CHARA_MOTION_CMD_DASHEFFECT			 3				// ダッシュエフェクト
#define CHARA_MOTION_CMD_JUMPEFFECT			 4				// ジャンプエフェクト
#define CHARA_MOTION_CMD_DAMAGEEFFECT		 5				// ダメージエフェクト
#define CHARA_MOTION_CMD_LANDINGEFFECT		 6				// 着地エフェクト
#define CHARA_MOTION_CMD_DASHINGEFFECT		 7				// ダッシュ中エフェクト
#define CHARA_MOTION_CMD_ENEMYSLASHEFFECT	 8				// エネミースラッシュエフェクト
#define CHARA_MOTION_CMD_BOSSSTRIKEEFFECT	 9				// ボス攻撃エフェクト
#define CHARA_MOTION_CMD_KICKEFFECT			10				// キックエフェクト
#define CHARA_MOTION_CMD_BULLET				11				// 弾発射
#define CHARA_MOTION_CMD_BOSSBULLET			12				// ボス弾発射
#define CHARA_MOTION_CMD_SETCT				13				// 弾が再び出るまでの時間
#define CHARA_MOTION_CMD_DELETE 			14				// キャラクター削除


#define CHARA_MOTION_CMD_SE					50				// SE再生
#define CHARA_MOTION_CMD_VOICE				51				// ボイス再生

#define ENEMY_SE_ATTACK						0				// エネミー攻撃SE
#define ENEMY_SE_DAMAGE						1				// エネミーSE
#define PLAYER_SE_JUMP						2				// プレイヤージャンプSE
#define PLAYER_SE_KICK						3				// プレイヤーキックSE
#define PLAYER_SE_DAMAGED					4				// プレイヤーダメージSE
#define PLAYER_SE_LANDING					5				// プレイヤー着地SE
#define PLAYER_SE_DASH						6				// プレイヤーダッシュSE
#define PLAYER_SE_GAMEOVER					7				// ゲームオーバーSE

#define PLAYER_VOICE_JUMP					0				// ジャンプボイス
#define PLAYER_VOICE_DAMAGED				1				// ダメージボイス
#define PLAYER_VOICE_ATTACK					2				// 攻撃ボイス

#define BOSS_VOICE_ATTACK					0				// ボス攻撃ボイス
#define BOSS_VOICE_SHOT						1				// ボス遠距離ボイス

// キャラクタモーション構造体
struct CHARA_MOTION
{
	int		mirror_lr;										// 左右反転するなら1, しないなら0
	CHARA_MOTION_ITEM	item[CHARA_MOTION_ITEM_MAX];		// モーションアイテム
};


namespace
{
	static constexpr auto PT_PLAYER_R_STAND		 =  0;		// 右立ちモーションID
	static constexpr auto PT_PLAYER_L_STAND		 =  1;		// 左立ちモーションID
	static constexpr auto PT_PLAYER_R_WALK		 =  2;		// 右走りモーションID
	static constexpr auto PT_PLAYER_L_WALK		 =  3;		// 左走りモーションID
	static constexpr auto PT_PLAYER_R_DASH		 =  4;		// 右ダッシュモーションID
	static constexpr auto PT_PLAYER_L_DASH		 =  5;		// 左ダッシュモーションID
	static constexpr auto PT_PLAYER_R_JUMP_UP	 =  6;		// 右ジャンプ上昇モーションID
	static constexpr auto PT_PLAYER_L_JUMP_UP	 =  7;		// 左ジャンプ上昇モーションID
	static constexpr auto PT_PLAYER_R_JUMP_DOWN  =  8;		// 右ジャンプ降下モーションID
	static constexpr auto PT_PLAYER_L_JUMP_DOWN  =  9;		// 左ジャンプ降下モーションID
	static constexpr auto PT_PLAYER_R_DAMAGED	 = 10;		// 右ダメージモーションID
	static constexpr auto PT_PLAYER_L_DAMAGED	 = 11;		// 左ダメージモーションID
	static constexpr auto PT_PLAYER_R_KICK_1	 = 12;		// 右キック前モーションID
	static constexpr auto PT_PLAYER_L_KICK_1	 = 13;		// 左キック前モーションID
	static constexpr auto PT_PLAYER_R_KICK_2	 = 14;		// 右キック中モーションID
	static constexpr auto PT_PLAYER_L_KICK_2	 = 15;		// 左キック中モーションID
	static constexpr auto PT_PLAYER_R_KICK_3	 = 16;		// 右キック後モーションID
	static constexpr auto PT_PLAYER_L_KICK_3	 = 17;		// 左キック後モーションID
												 
	static constexpr auto PT_ENEMY1_R_RUN		 = 18;		// エネミー1の右歩きモーションID
	static constexpr auto PT_ENEMY1_L_RUN		 = 19;		// エネミー1の左歩きモーションID
	static constexpr auto PT_ENEMY1_R_ATTACK	 = 20;		// エネミー1の右攻撃モーションID
	static constexpr auto PT_ENEMY1_L_ATTACK	 = 21;		// エネミー1の左攻撃モーションID
												 
	static constexpr auto PT_ENEMY2_R_IDLE		 = 22;		// エネミー2の右向き待機モーション
	static constexpr auto PT_ENEMY2_L_IDLE		 = 23;		// エネミー2の左向き待機モーション
	static constexpr auto PT_ENEMY2_R_ATTACK	 = 24;		// エネミー2の右向き攻撃モーション
	static constexpr auto PT_ENEMY2_L_ATTACK	 = 25;		// エネミー2の左向き攻撃モーション
												 
	static constexpr auto PT_BOSS_R_IDLE		 = 26;		// ボスの右向き待機モーション
	static constexpr auto PT_BOSS_L_IDLE		 = 27;		// ボスの左向き待機モーション
	static constexpr auto PT_BOSS_R_MOVE_SIDE	 = 28;		// ボスの右向き横移動モーション
	static constexpr auto PT_BOSS_L_MOVE_SIDE	 = 29;		// ボスの左向き横移動モーション
	static constexpr auto PT_BOSS_R_MOVE_UP		 = 30;		// ボスの右向き上移動モーション
	static constexpr auto PT_BOSS_L_MOVE_UP		 = 31;		// ボスの左向き上移動モーション
	static constexpr auto PT_BOSS_R_MOVE_DOWN	 = 32;		// ボスの右向き下移動モーション
	static constexpr auto PT_BOSS_L_MOVE_DOWN	 = 33;		// ボスの左向き下移動モーション
	static constexpr auto PT_BOSS_R_SLASH		 = 34;		// ボスの右向き斬撃モーション
	static constexpr auto PT_BOSS_L_SLASH		 = 35;		// ボスの左向き斬撃モーション
	static constexpr auto PT_BOSS_R_SHOT		 = 36;		// ボスの右向きショットモーション
	static constexpr auto PT_BOSS_L_SHOT		 = 37;		// ボスの左向きショットモーション
	static constexpr auto PT_BOSS_R_DAMAGE		 = 38;		// ボスの右向きダメージモーション
	static constexpr auto PT_BOSS_L_DAMAGE		 = 39;		// ボスの左向きダメージモーション
												 
	static constexpr auto PT_EFFECT_R_RUN		 = 40;		// 右向き走りエフェクト
	static constexpr auto PT_EFFECT_L_RUN		 = 41;		// 左向き走りエフェクト
	static constexpr auto PT_EFFECT_R_JUMP		 = 42;		// 右向きジャンプエフェクト
	static constexpr auto PT_EFFECT_L_JUMP		 = 43;		// 左向きジャンプエフェクト
	static constexpr auto PT_EFFECT_R_LANDING	 = 44;		// 右向き着地エフェクト
	static constexpr auto PT_EFFECT_L_LANDING	 = 45;		// 左向き着地エフェクト
	static constexpr auto PT_EFFECT_ALL_DAMAGED  = 46;		// ダメージエフェクト
	static constexpr auto PT_EFFECT_R_DASH		 = 47;		// 右向きダッシュエフェクト
	static constexpr auto PT_EFFECT_L_DASH		 = 48;		// 左向きダッシュエフェクト
	static constexpr auto PT_EFFECT_R_KICK		 = 49;		// 右向きキックエフェクト
	static constexpr auto PT_EFFECT_L_KICK		 = 50;		// 左向きキックエフェクト
	static constexpr auto PT_EFFECT_R_SHOT		 = 51;		// 右向き弾エフェクト
	static constexpr auto PT_EFFECT_L_SHOT		 = 52;		// 左向き弾エフェクト
	static constexpr auto PT_EFFECT_R_SLASH		 = 53;		// 敵の右向き攻撃エフェクト
	static constexpr auto PT_EFFECT_L_SLASH		 = 54;		// 敵の左向き攻撃フェクト
	static constexpr auto PT_EFFECT_R_BOMB		 = 55;		// 敵の右向き死亡エフェクト
	static constexpr auto PT_EFFECT_L_BOMB		 = 56;		// 敵の左向き死亡フェクト
	static constexpr auto PT_EFFECT_R_BOSSSHOT	 = 57;		// ボスの右向き弾エフェクト
	static constexpr auto PT_EFFECT_L_BOSSSHOT	 = 58;		// ボスの左向き弾エフェクト
	static constexpr auto PT_EFFECT_R_BOSSSTRIKE = 59;		// ボスの右向き攻撃エフェクト
	static constexpr auto PT_EFFECT_L_BOSSSTRIKE = 60;		// ボスの左向き攻撃エフェクト
	static constexpr auto PT_EFFECT_ALL_LIFE	 = 61;		// ライフエフェクト
	static constexpr auto PT_EFFECT_ALL_SITEM	 = 62;		// スコアアイテムエフェクト
}

extern struct CHARA_MOTION tblMotion[];						// キャラクタ動作テーブル
