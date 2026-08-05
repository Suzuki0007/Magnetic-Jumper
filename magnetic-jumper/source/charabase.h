#pragma once
#include "DxLib.h"
#include "mymath.h"
#include "mapdata.h"
#include "sounditemse.h"

namespace
{
	static constexpr auto PT_PLAYER_STAND = 0;														// プレイヤのスタンドモーションID
	static constexpr auto PT_PLAYER_WALK = 51;														// プレイヤーの歩きモーションID
	static constexpr auto PT_PLAYER_DASH = 90;														// プレイヤーのダッシュモーションID
	static constexpr auto PT_PLAYER_JUMP_UP = 120;													// プレイヤーのジャンプ上昇モーションID
	static constexpr auto PT_PLAYER_JUMP_DOWN = 150;												// プレイヤーのジャンプ降下モーションID
	static constexpr auto PT_PLAYER_DAMAGED = 180;													// プレイヤーのダメージモーションID
	static constexpr auto PT_PLAYER_KICK_1 = 210;													// プレイヤーのキック前モーションID
	static constexpr auto PT_PLAYER_KICK_2 = 225;													// プレイヤーのキック中モーションID
	static constexpr auto PT_PLAYER_KICk_3 = 240;													// プレイヤーのキック後モーションID
	static constexpr auto _PT_PLAYER_ALLNUM_ = 250;													// プレイヤーの最大モーションID

	static constexpr auto PT_ENEMY_IDLE = 0;														// エネミーの待機モーションID
	static constexpr auto PT_ENEMY_ATTACK = 60;														// エネミーの攻撃モーションID
	static constexpr auto PT_ENEMY2_IDLE = 220;														// エネミー2の待機モーションID
	static constexpr auto PT_ENEMY2_ATTACK = 300;													// エネミー2の攻撃モーションID
	static constexpr auto PT_BOSS_IDLE = 500;														// ボスの待機モーションID
	static constexpr auto PT_BOSS_MOVE_SIDE = 600;													// ボスの横移動モーションID
	static constexpr auto PT_BOSS_MOVE_UP = 700;													// ボスの上移動モーションID
	static constexpr auto PT_BOSS_MOVE_DOWN = 800;													// ボスの下移動モーションID
	static constexpr auto PT_BOSS_SLASH = 900;														// ボスの斬撃モーションID
	static constexpr auto PT_BOSS_SHOT = 1000;														// ボスのショットモーションID
	static constexpr auto PT_BOSS_DAMAGE = 1100;													// ボスのダメージのモーションID
	static constexpr auto _PT_ENEMY_ALLNUM_ = 1200;													// エネミーの最大モーションID

	static constexpr auto _PT_GIMMICK_ALLNUM_ = 10;													// ギミックの最大モーションID

}

static constexpr auto PT_EFFECT_RUN = 40;															// 走りエフェクトのモーションID
static constexpr auto PT_EFFECT_JUMP = 42;															// ジャンプエフェクトのモーションID
static constexpr auto PT_EFFECT_LANDING = 44;														// 着地エフェクトのモーションID
static constexpr auto PT_EFFECT_DAMAGED = 46;														// ダメージエフェクトのモーションID
static constexpr auto PT_EFFECT_DASH = 47;															// ダッシュエフェクトのモーションID
static constexpr auto PT_EFFECT_KICK = 49;															// キックエフェクトのモーションID
static constexpr auto PT_EFFECT_SHOT = 51;															// 弾エフェクトのモーションID
static constexpr auto PT_EFFECT_SLASH = 53;															// 斬撃エフェクトのモーションID
static constexpr auto PT_EFFECT_BOMB = 55;															// 爆発エフェクトのモーションID
static constexpr auto PT_EFFECT_BOSSSHOT = 57;														// ボス弾エフェクトのモーションID
static constexpr auto PT_EFFECT_BOSSSTRIKE = 59;													// ボス斬撃エフェクトのモーションID
static constexpr auto PT_EFFECT_LIFE = 61;															// ライフエフェクトのモーションID
static constexpr auto PT_EFFECT_SITEM = 63;															// スコアアイテムエフェクトのモーションID
static constexpr auto _PT_EFFECT_ALLNUM_  = 200;													// エフェクトの最大モーションID

class CharaBase
{
public:
	explicit CharaBase();																			// コンストラクタ
	virtual ~CharaBase();																			// デストラクタ
	virtual void Input();																			// 入力
	virtual void Process();																			// 処理
	virtual void Draw(MATRIX mView);																// 描画

	VECTOR GetPos()			const { return _pos; }													// 座標
	auto GetX()				const { return _pos.x; }												// X軸座標
	auto GetY()				const { return _pos.y; }												// Y軸座標
	auto GetHX()			const { return _rect.x; }												// 当たり判定矩形のX座標
	auto GetHY()			const { return _rect.y; }												// 当たり判定矩形のY座標
	auto GetHH()			const { return _rect.h; }												// 当たり判定矩形の高さ
	auto GetHW()			const { return _rect.w; }												// 当たり判定矩形の幅
	auto GetHP()			const { return _hp; }													// 現在の体力
	auto GetMaxHP()			const { return _maxhp; }												// 最大体力
	auto GetArrow()			const { return _arrow; }												// 向き
	auto GetMotId()			const { return _motId; }												// モーションID
	auto GetMotCnt()		const { return _motcnt; }												// モーションカウント
	auto GetAnimCnt()		const { return _animcnt; }												// アニメーションカウント
	auto GetUseGravity()	const { return _useGravity; }											// 重力処理
	auto GetGravity()		const { return _gravity; }												// 重力加速値
	auto GetStand()			const { return _stand; }												// 床に立っているかどうか
	auto GetUse()			const { return _use; }													// 使用中かどうか
	auto GetSpeed()			const { return _speed; }												// 移動速度
	auto GetIsDamage()		const { return _isdamage; }												// ダメージ状態かどうか
	auto GetDamagecnt()		const { return _isdamagecnt; }											// ダメージ状態のカウント
	auto GetDirX()			const { return _dirX; }													// X方向ベクトル
	auto GetDirY()			const { return _dirY; }													// Y方向ベクトル
	auto GetNum()			const { return _num; }													// 数数える用


	void SetPos(VECTOR pos)				{ _pos = pos; }												// 位置を設定
	void SetX(int x)					{ _pos.x = static_cast<float>(x); }							// X軸座標
	void SetY(int y)					{ _pos.y = static_cast<float>(y); }							// Y軸座標
	void SetHX(int hx)					{ _rect.x = hx; }											// 当たり判定矩形のX座標
	void SetHY(int hy)					{ _rect.y = hy; }											// 当たり判定矩形のY座標
	void SetHW(int hw)					{ _rect.w = hw; }											// 当たり判定矩形の幅
	void SetHH(int hh)					{ _rect.h = hh; }											// 当たり判定矩形の高さ
	void SetSpeed(int speed)			{ _speed = speed; }											// 移動速度
	void SetHP(int hp)					{ _hp = hp; }												// 現在の体力
	void SetMaxHP(int maxhp)			{ _maxhp = maxhp; }											// 最大体力
	void SetArrow(int arrow)			{ _arrow = arrow; }											// 向き
	void SetMotId(int motId)			{ _motId = motId; }											// モーションID
	void SetMotCnt(int motcnt)			{ _motcnt = motcnt; }										// モーションカウント
	void SetAnimCnt(int animcnt)		{ _animcnt = animcnt; }										// アニメーションカウント
	void SetUseGravity(int useGravity)	{ _useGravity = useGravity; }								// 重力処理
	void SetGravity(int gravity)		{ _gravity = gravity; }										// 重力加速値
	void SetStand(int stand)			{ _stand = stand; }											// 床に立っているか
	void SetUse(bool use)				{ _use = use; }												// 使用しているか
	void SetIsCursor(bool isCursor)		{ _isCursor = isCursor; }									// カーソルが有効かどうか
	void SetIsDamage(bool isdamage)		{ _isdamage = isdamage; }									// ダメージ状態かどうか
	void SetIsDmagecnt(int cnt)			{ _isdamagecnt = cnt; }										// ダメージ状態のカウント
	void SetDirX(float dirX)			{ _dirX = dirX; }											// X方向ベクトル
	void SetDirY(float dirY)			{ _dirY = dirY; }											// Y方向ベクトル
	void SetNum(int num)				{ _num = num; }												// 数数える用

	// キャラのモーション変更（CharaBase共通化）
	void ChangeMotion(int motion);																	// モーション変更
	int SearchFrame(int frameId);																	// 指定モーションのフレーム数を取得

	MYRECT GetHitRectFromChara();																	// キャラの当たり判定矩形を取得
	MYRECT GetHitRectFromFrame(int frameId, int hitrectIndex, int cx, int cy, int mirror_lr);		// 指定フレームの当たり判定矩形を取得

	void SetBullet(float x, float y, int arrow);													// 弾の初期位置と向きを設定
	void SetDirection(float dirX, float dirY);														// 方向ベクトルを設定

protected:
	VECTOR _pos;																					// 座標
	VECTOR _posPre;																					// 1フレーム前の座標
	MYRECT _rect;																					// 当たり判定矩形
	int	_speed;																						// 移動速度
	int _hp;																						// 現在の体力
	int _maxhp;																						// 最大体力
	int _arrow;																						// 向き
	int _motId;																						// モーションID
	int _motcnt;																					// モーションカウント
	int _animcnt;																					// アニメーションカウント
	int _useGravity;																				// 重力処理
	int _gravity;																					// 重力加速値
	int _stand;																						// 床に立っているかどうか
	int _deathcnt;																					// 死亡時カウント
	int _isdamagecnt;																				// ダメージ時カウント
	int _arrowCnt;																					// 向き変更するのにかかる時のカウント
	int _num;																						//数数える用
	float _dirX;																					// X方向ベクトル
	float _dirY;																					// Y方向ベクトル
	bool _useDirection;																				// 方向ベクトルを使用するかどうか
	bool _use;																						// 使用中かどうか
	bool _isCursor;																					// カーソルが有効かどうか
	bool _isMagnet;																					// 引力攻撃をしたかどうか
	bool _isdeath;																					// 死亡したかどうか
	bool _jumpSEPlayed;																				// ジャンプSEを再生したかどうか
	bool _isdamage;																					// ダメージ受けてるか

	int _debugViewCollision;																		// コリジョン表示の有無

	SoundItemSE* _seJump;																			// ジャンプSE
	SoundItemSE* _seAttack;																			// 攻撃SE
	SoundItemSE* _seDamage;																			// ダメージSE
	SoundItemSE* _seLanding;																		// 着地SE
	SoundItemSE* _seDash;																			// ダッシュSE
	SoundItemSE* _seWork;																			// 歩きSE
};