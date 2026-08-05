#pragma once
#include "charabase.h"

class EnemyBase : public CharaBase
{
public:
	EnemyBase();																// コンストラクタ
	virtual ~EnemyBase();														// デストラクタ

	virtual void Process()override;												// 計算処理
	virtual void Draw(MATRIX mView)override;									// 描画処理

	MYCIRCLE _serchCircle;														// 探索円

	auto GetSearchRadius() const { return _serchCircle.r; }						// 探索半径を取得
	auto GetisCursor() const { return _isCursor; }								// カーソルが乗っているかどうかを取得
	bool IsAttacking() const { return _isAttacking; }							//  攻撃中かどうかを取得
	bool IsMoving() const { return _isMoving; }									//  移動中かどうかを取得
	auto GetWaitTimer() const { return _waitTimer; }							// 待機時間カウントを取得
	auto GetWaitTimerMax() const { return _waitTimerMax; }						// 待機時間の最大値を取得

	void SetSearchRadius(int r) { _serchCircle.r = r; }							// 探索半径を設定
	void SetAttacking(bool v) { _isAttacking = v; }								//  攻撃中かどうかを設定
	void SetMoving(bool v) { _isMoving = v; }									//  移動中かどうかを設定
	void SetWaitTimer(int timer) { _waitTimer = timer; }						// 待機時間カウントを設定
	void SetWaitTimerMax(int timerMax) { _waitTimerMax = timerMax; }			// 待機時間の最大値を設定

	void SetisCursor(int isCursor);												// カーソルが乗っているかどうかを設定
protected:
	int _cgLockOn;																// ロックオン画像ID
	int _cgEnemy[_PT_ENEMY_ALLNUM_];											// 敵の画像ID
	bool _isAttacking;															// 攻撃中かどうか
	bool _isMoving;																// 移動中かどうか

	int _isCursor;																// カーソルが乗っているかどうか

	int _blink_threshold;														// 点滅開始までの残りフレーム数
	int _blink_interval;														// 点滅の速度
	bool _visible = true;														// 描画するか
	int _waitTimerMax;															// 待機時間の最大値
	int _waitTimer;																// 待機時間カウント
	SoundItemSE* _seCursor;														// ロックオン音
};

