#include "enemybase.h"

// コンストラクタ
EnemyBase::EnemyBase() : CharaBase()
{
	_pos = VGet(0, 0, 0);														// 座標
	_rect = { 0, 0, 0, 0 };														// 当たり判定矩形
	_serchCircle = {0, 0, 0 };													// 探索円
	_hp = 0;																	// 現在の体力
	_maxhp = 0;																	// 最大体力
	_arrow = 0;																	// 向き
	_motId = 0;																	// モーションID
	_animcnt = 0;																// アニメーションカウント
	_gravity = 0;																// 重力
	_use = false;																// 使用中かどうか
	_isAttacking = false;														// 攻撃中かどうか
	_isMoving = false;															// 移動中かどうか
	_isCursor = 0;																// カーソルが乗っているかどうか
	_seCursor = nullptr;														// ロックオン音
	_waitTimerMax = 0;															// 待機時間の最大値
	_waitTimer = 0;																// 待機時間カウント
	_blink_threshold = 60;														// 点滅開始までの残りフレーム数
	_blink_interval = 6;														// 点滅の速度
	_visible = false;															// 描画するか

	// 敵の画像IDを初期化
	for (int i = 0; i < _PT_ENEMY_ALLNUM_; i++)
	{
		_cgEnemy[i] = -1;														// 画像を初期化
	}
	_cgLockOn = LoadGraph("res/Lock_on.png");									// ロックオン画像を読み込み	
	_seCursor = new SoundItemSE("res/se/Lockon.mp3", "enemy_lockon");			// ロックオン音
}

// デストラクタ
EnemyBase::~EnemyBase()
{
	// 敵の画像IDを削除
	for (int i = 0; i < _PT_ENEMY_ALLNUM_; i++)
	{
		// 画像が存在するなら削除
		if(_cgEnemy[i] != -1)				// 画像が存在するなら
		{
			DeleteGraph(_cgEnemy[i]);		// 画像を削除
		}
	}

	DeleteGraph(_cgLockOn);					// ロックオン画像を削除
}

// 計算処理
void EnemyBase::Process()
{
	// 何もしない
}

// 描画処理
void EnemyBase::Draw(MATRIX mView)
{
	// 何もしない
}

// カーソルが乗っているかどうかを設定
void EnemyBase::SetisCursor(int isCursor)
{
	// カーソルが乗った瞬間に音を鳴らす
	if(_isCursor == 0 && isCursor != 0)			// カーソルが乗った瞬間
	{
		// ロックオン音再生
		if(_seCursor)							// ロックオン音があれば
		{
			_seCursor->Play();					// ロックオン音再生
		}
	}
	_isCursor = isCursor;						// カーソルが乗っているかどうかを設定
}