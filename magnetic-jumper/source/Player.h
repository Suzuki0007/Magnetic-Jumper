#pragma once
#include "charabase.h"
#include "scenegamemain.h"
#include "sounditemse.h"
#include "sounditemoneshot.h"

class SceneGameMain;	// 前方宣言

class Player : public CharaBase
{
public:
	Player(SceneGameMain* scene);			// コンストラクタ
	virtual ~Player();	// デストラクタ
	void Input() override;		// 入力
	void Process() override;	// 計算
	void Draw(MATRIX mView)override;		// 描画

	auto GetHitNoCnt()	const { return _hitNoCnt; }
	auto GetStand()		const { return _stand; } // Getterを追加
	auto GetOnLaunchPad() const { return _onLaunchPad; }
	auto GetDebugViewCollision() const { return _debugViewCollision != 0; } // 追加
	auto GetMagnetnum() const { return _Magnetnum; }
	auto GetNoGravityTimer() const { return _noGravityTimer; }
	auto GetJumpnum() const { return _jumpnum; }
	auto GetIsMagnet() const { return _isMagnet; }
	auto GetNoGravity() const { return _noGravity; }
	auto GetLaunchPadCooldown() const { return _launchPadCooldown; }
	auto GetHighJump() const { return _highjump; }
	auto GetHasJumped() const { return _hasJumped; }
	auto GetKickJumpDown() const { return _kickjumpdown; }
	// public メソッドの適切な位置に追加（クラス定義内）

	void StopDash();               // 強制的にダッシュを解除する
	void SetHitNoCnt(int cnt)	{ _hitNoCnt = cnt; }
	void SetMagnetnum(int cnt) { _Magnetnum = cnt; }
	void SetIsMagnet(bool isMagnet) { _isMagnet = isMagnet; }
	void SetDamageInvincible(bool isDamageInvincible) { _isDamageInvincible = isDamageInvincible; }
	void SetOnLaunchPad(bool on) { _onLaunchPad = on; }
	void SetNoGravity(bool flag) { _noGravity = flag; }
	void SetNoGravityTimer(int timer) { _noGravityTimer = timer; }
	void SetJumpnum(int num) { _jumpnum = num; }
	void SetStand(int stand) { _stand = stand; }
	void SetGravity(int gravity) { _gravity = gravity; }
	void SetAttack(bool _bAttack) { this->_bAttack = _bAttack; }
	void SetLaunchPadCooldown(int val) { _launchPadCooldown = val; }
	void SetHighJump(bool hj) { _highjump = hj; }
	void SetHasJumped(bool v) { _hasJumped = v; }
	void SetCanDash(bool cd) { _canDash = cd; }
	void SetKickJumpDown(bool kjd) { _kickjumpdown = kjd; }


	bool IsDamageInvincible() const { return _isDamageInvincible; }

	SceneGameMain* GetSceneGameMain() const { return _sceneGameMain; } // public getter for _sceneGameMain

	void RLaunchPadDash();
	void LLaunchPadDash();

	void ResetLandingFlag();

	void SetDamage();
	
	void SetToStandMotion();

	void SavePrevPos();       // 移動前の位置を保存
	void RestorePrevPos();    // 保存位置へ戻す
	void RespawnAtSaved();    // プレイヤー固有のリスポーン座標へ移動

	//void Respawn();  // リスポーン処理

protected:
	int  _dashCount; // ダッシュ残りフレーム
	int  _dashSpeed; // ダッシュ速度
	int _dashElapsed; // ダッシュ経過フレーム数（3段キック用には不要）
	int _kickStep; // キックのステップ管理（0:キック前、1:キック1, 2:キック2, 3:キック3）
	int _hitNoCnt; // 無敵時間用カウンタ
	int _Magnetcnt; // 磁石攻撃の回数カウント
	int _jumpnum; // ジャンプ回数カウント（2段ジャンプ用）
	int _noGravityTimer;      // 重力無効タイマー
	int _prevStand; // 前フレームのスタンド状態（着地判定用）
	int _Magnetnum; // 磁石攻撃の回数カウント
	int _launchPadCooldown; // 発射台クールタイム（フレーム）
	int _jumptimer; // ジャンプ時間カウンタ

	bool _firstLanding; // 初回着地かどうか
	bool _noGravity;      // 重力無効フラグ
	bool _isMagnet; // 磁石攻撃を受けているかどうか
	bool _dashing; // ダッシュ中か
	bool _canDash; // ダッシュ可能フラグ追加
	bool _isDamageInvincible;// 無敵状態中に点滅させるかどうか
	bool _bAttack;	// 攻撃中であるか
	bool _onLaunchPad;
	bool _highjump; // 高くジャンプするかどうか
	bool _hasJumped;// ジャンプしたかどうか
	bool _kickjumpdown; // キックジャンプで落下中かどうか

	int _responX;
	int _responY; // リスポーン位置

	int _cgChara[_PT_PLAYER_ALLNUM_]; // キャラの画像ID
	SoundItemOneShot* _voiceJump;	// ジャンプボイス
	SoundItemOneShot* _voiceDamaged;	// ダメージボイス
	SoundItemOneShot* _voiceAttack;	// 攻撃ボイス
	SoundItemOneShot* _voiceDash;	// ダッシュボイス
	SoundItemOneShot* _voiceAttack2;
	SoundItemOneShot* _voiceJump2;
	SoundItemOneShot* _voiceDash2;
	SceneGameMain* _sceneGameMain;	// シーンゲームメインへのポインタ

	void PlayRandomVoice2in5(SoundItemOneShot* v1, SoundItemOneShot* v2);
	void PlayJumpVoice();
	void PlayDashVoice();
	void PlayAttackVoice();
};

