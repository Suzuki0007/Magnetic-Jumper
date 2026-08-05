#include "bossbase.h"
#include "motiondata.h"
#include "framedata.h"

//コンストラクタ
BossBase::BossBase() : EnemyBase()
{
	_pos = VGet(0, 0, 0);
	_rect = { 0, 0, 0, 0 };
	_maxhp = 0;
	_hp = _maxhp;
	_arrow = 0;
	_motId = 0;
	_animcnt = 0;
	_gravity = 0;
	_use = false;
	_dirX = 0.0f;
	_dirY = 0.0f;
	_isAttacking = false; // 攻撃中フラグの初期化
	_isMoving = false; // 移動中フラグの初期化
	_isCursor = 0; // ★追加：未初期化警告対応

	for (int i = 0; i < _PT_ENEMY_ALLNUM_; i++)
	{
		_cgBoss[i] = -1;
	}

	_voicestrike = new SoundItemOneShot("res/voice/boss/Boss_strike.wav", "boss_strike");
	_voicedshot = new SoundItemOneShot("res/voice/boss/Boss_shot.wav", "boss_dshot");
	_voicedamage = new SoundItemOneShot("res/voice/boss/Boss_damaged.wav", "boss_damage");
	_voicedeath = new SoundItemOneShot("res/voice/boss/Boss_dead.wav", "boss_death");
}

//デストラクタ
BossBase::~BossBase()
{
	for (int i = 0; i < _PT_ENEMY_ALLNUM_; i++)
	{
		if(_cgBoss[i] != -1)
		{
			DeleteGraph(_cgBoss[i]);
		}
	}
	
	if(_voicestrike)
	{
		_voicestrike->Stop();
	}
	if(_voicedshot)
	{
		_voicedshot->Stop();
	}
	if(_voicedamage)
	{
		_voicedamage->Stop();
	}
}

//入力
void BossBase::Input()
{
	// 基底クラスでは何もしない
}

//計算
void BossBase::Process()
{
	// 基底クラスでは何もしない
}

//描画
void BossBase::Draw(MATRIX mView)
{
	// 基底クラスでは何もしない
}