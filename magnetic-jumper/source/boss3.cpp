#include "boss3.h"
#include "framedata.h"
#include "motiondata.h"
#include "gamemain.h"
#include "mydraw.h"
#include "player.h"   // プレイヤー座標参照のため
#include <cmath>      // 正規化で使用

namespace {
	// 右向き(+X)へずらす量。左向き時は自動で反転
	constexpr int kBoss3MuzzleOffsetX = 180;
	// 上下の微調整
	constexpr int kBoss3MuzzleOffsetY = -300;
}
// コンストラクタ
Boss3::Boss3(SceneGameMain* snece) : BossBase(), _scenegamemain(snece)
{
	_pos = VGet(0, 0, 0);
	_rect = { -50, -430, 100, 200 };
	_maxhp = 3;
	_hp = _maxhp;
	_arrow = 1;
	_motId = PT_BOSS_R_IDLE;
	_animcnt = 0;
	_motcnt = 0;
	_gravity = 0;
	_use = true;
	_isCursor = 0;
	_dirX = 1.0f;
	_dirY = 0.0f;
	_waitTimerMax = 180; // 待機時間の最大値
	_waitTimer = 0; // 待機時間カウンタ
	_debugViewCollision = 0;

	LoadDivGraph("res/boss/boss_wait.png", 41, 41, 1, 640, 576, &_cgBoss[PT_BOSS_IDLE]);
	//LoadDivGraph("res/boss/boss_move_side.png", 50, 50, 1, 640, 576, &_cgBoss[PT_BOSS_MOVE_SIDE]);
	LoadDivGraph("res/boss/boss_shot3.png", 49, 49, 1, 640, 576, &_cgBoss[PT_BOSS_SHOT]);
	LoadDivGraph("res/boss/boss_damaged.png", 23, 23, 1, 640, 576, &_cgBoss[PT_BOSS_DAMAGE]);

	_voicedeath = new SoundItemOneShot("res/voice/boss/Boss_dead.wav", "boss_death");
	_seDamage = new SoundItemSE("res/se/enemybom.mp3", "enemy_damage");
}

// デストラクタ
Boss3::~Boss3()
{
	// 何もしない
}
void Boss3::SetBoss3Damage()
{
	_isdamage = true;
	_isdamagecnt = 20;
	_isAttacking = false;
	_isMoving = false;

	if(_arrow < 0)
	{
		ChangeMotion(PT_BOSS_L_DAMAGE);
	}
	else
	{
		ChangeMotion(PT_BOSS_R_DAMAGE);
	}
}

// 入力
void Boss3::Input()
{
	// 開発用
	if(gPad._trg & PAD_INPUT_4)
	{	// [a]キーでコリジョン表示切替
		_debugViewCollision = 1 - _debugViewCollision;	// 0と1を入れ替える
	}
}

// 計算
void Boss3::Process()
{
	if(_isdamage)
	{
		if(--_isdamagecnt <= 0) _isdamage = false;
	}
	if(_waitTimer > 0)
	{
		_waitTimer--;
	}

	if(!_isdeath && _hp <= 0)
	{
		_isdeath = true;
		_deathcnt = 180; // 3秒復活(60fps)
		_use = false;

		ChangeMotion(PT_BOSS_R_IDLE); // 待機モーションにする
		_motcnt = 0;                 // モーションフレームカウンタリセット
		_animcnt = 0;                // アニメカウントリセット
		_isAttacking = false;        // 攻撃フラグクリア
		_isMoving = false;           // 復活まで移動しないように

		_seDamage->Play(); // ダメージ音
		_voicedeath->Play(); // 死亡音
		//_voicedamage->Play(); // ダメージ音再生
		// エフェクトを発生させる（右向き／左向きに合わせて motId を選ぶ）
		int effectMot = (_arrow >= 0) ? PT_EFFECT_R_BOMB : PT_EFFECT_L_BOMB;
		_scenegamemain->AddEnemyDeathEffect(VGet(_pos.x, _pos.y, 0.0f), _arrow, effectMot);
	}

	// 死亡状態でタイマーが残っている場合
	if(_isdeath && _deathcnt > 0)
	{
		_deathcnt--;
	}

	if(_isdeath)
	{
		return;
	}
	int motChg = -1; // -1ならモーション変更なし
	switch(_motId)
	{
	case PT_BOSS_R_IDLE:
	case PT_BOSS_L_IDLE:
		motChg = -1;
		break;
	case PT_BOSS_R_SHOT:
	case PT_BOSS_L_SHOT:
		motChg = -1;
		break;
	case PT_BOSS_R_DAMAGE:
	case PT_BOSS_L_DAMAGE:
		motChg = -1;
		break;
	}

	if((_motId == PT_BOSS_L_SHOT || _motId == PT_BOSS_R_SHOT))
	{
		if(!_isAttacking)
		{
			_isAttacking = true;
		}
	}
	else
	{
		// 攻撃モーションから抜けたらフラグを落とす。
		if(_isAttacking)
		{
			_isAttacking = false;
			// 攻撃終了後は走るモーションへ（motiondata側で遷移していれば二重にならない）
			if(_motId != PT_BOSS_L_IDLE && _motId != PT_BOSS_R_IDLE)
			{
				if(_arrow > 0)
				{
					ChangeMotion(PT_BOSS_R_IDLE);
				}
				else
				{
					ChangeMotion(PT_BOSS_L_IDLE);
				}
			}
		}
	}


	// モーションは変更されないか？
	if(motChg == -1 || motChg == _motId)
	{
		// モーション分移動
		// mx,myに移動値を得る
		int mx, my;
		mx = tblMotion[_motId].item[_motcnt].mx;
		my = tblMotion[_motId].item[_motcnt].my;
		// 移動してみる
		_pos.x += static_cast<float>(mx);
		_pos.y += static_cast<float>(my);

		_animcnt++;
		// モーションの今のフレームは終了したか？
		if(tblMotion[_motId].item[_motcnt].frameCnt <= _animcnt)
		{
			// 次のフレームへ
			_motcnt++;
			_animcnt = 0;
			// 次のフレームはコマンドか？
			// コマンドが複数連続で処理できるように、ループをさせておく
			int loop = 1;
			while(loop == 1)
			{
				// コマンド分岐
				switch(tblMotion[_motId].item[_motcnt].frameId)
				{
				case CHARA_MOTION_CMD_LOOP:
				{	// モーションをループする(frameCntにモーションindex指定)
					int motionIndex = tblMotion[_motId].item[_motcnt].frameCnt;
					_motcnt = motionIndex;
					break;
				}
				case CHARA_MOTION_CMD_MOTION:
				{	// モーションを変更する(frameCntにモーションID指定)
					int motionId = tblMotion[_motId].item[_motcnt].frameCnt;
					motChg = motionId;
					loop = 0; // ループ終了
					break;
				}
				case CHARA_MOTION_CMD_BOSSBULLET:
				{
					// 弾を撃つ(frameCntに弾のモーションID指定)
					int chrId = tblMotion[_motId].item[_motcnt].frameCnt;
					int sub_x = tblMotion[_motId].item[_motcnt].mx;
					int sub_y = tblMotion[_motId].item[_motcnt].my;
					// シーンポインタが有効な場合のみ弾を作成して追加する（null チェック追加）
					// ここで SceneGameMain が保存した _bulletDirX3/_bulletDirY3 を使う
					if((_bulletDirX3 != 0.0f || _bulletDirY3 != 0.0f))
					{
						BossBullet* bossbullet = new BossBullet();
						// ：向きに応じて発射口オフセットを加算
						const int sign = (_arrow < 0) ? -1 : 1; // 左向き:-1, 右向き:+1
						const float spawnX = _pos.x + sub_x + sign * kBoss3MuzzleOffsetX;
						const float spawnY = _pos.y + sub_y + kBoss3MuzzleOffsetY;

						bossbullet->SetPos(VGet(spawnX, spawnY, 0.0f));

						// 発射直前のプレイヤー位置を狙う（再計算）
						float dirX = _bulletDirX3;
						float dirY = _bulletDirY3;
						float targetX = spawnX;
						float targetY = spawnY;

						if(_scenegamemain)
						{
							if(auto* player = _scenegamemain->GetPlayer())
							{
								targetX = static_cast<float>(player->GetX());
								targetY = static_cast<float>(player->GetY());
								float vx = targetX - spawnX;
								float vy = targetY - spawnY;
								float len = std::sqrt(vx * vx + vy * vy);
								if(len > 0.001f)
								{
									dirX = vx / len;
									dirY = vy / len;
								}
							}
						}
						bossbullet->SetDirection(dirX, dirY);      // ← 再計算した方向を使用
						bossbullet->SetTargetPos(VGet(targetX, targetY, 0.0f));
						bossbullet->SetUse(true);
						_scenegamemain->AddBossBullet(bossbullet);// エネミーの弾追加
					}
					// _scenegamemain が null の場合は弾を作らずスキップ（クラッシュ回避）
					_motcnt++;
				}
				case CHARA_MOTION_CMD_VOICE:
				{
					int motion = tblMotion[_motId].item[_motcnt].frameCnt;
					switch (motion)
					{
					case BOSS_VOICE_SHOT:
					{
						_voicedshot->Play();
						break;
					}
					break;
					}
				}
				case CHARA_MOTION_CMD_SETCT:
				{	// 待機(frameCntに待機時間指定)
					_waitTimer = _waitTimerMax;
					_motcnt++;
					break;
				}
				default:
				{	// コマンドじゃなかったのでループ終了
					loop = 0;
				}
				}
			}
		}
	}

	// モーションは変更されるか？
	if(motChg != -1 && motChg != _motId)
	{
		// 今と別のモーションに変更
		ChangeMotion(motChg);
	}
}

// 描画
void Boss3::Draw(MATRIX mView)
{
	if(_isdamage && (_isdamagecnt / 4) % 2 == 0)             //ダメージ受けたら点滅をします
	{
		return;
	}
	int x, y;
	int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);
	int cgId = tblFrame[frameId].cgId;
	if(tblMotion[_motId].mirror_lr == 1)
	{
		x = static_cast<int>(_pos.x - tblFrame[frameId].cx);
		y = static_cast<int>(_pos.y - tblFrame[frameId].cy);
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);
		world.x += tblFrame[frameId].w / 2;
		world.y += tblFrame[frameId].h / 2;
		MyDrawModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgBoss[cgId]);
	}
	else
	{
		x = static_cast<int>(_pos.x) - (tblFrame[frameId].w - tblFrame[frameId].cx);
		y = static_cast<int>(_pos.y) - tblFrame[frameId].cy;
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);
		world.x += tblFrame[frameId].w / 2;
		world.y += tblFrame[frameId].h / 2;
		MyDrawTurnModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgBoss[cgId]);
	}

	// ロックオン表示（他敵と同様）
	if(GetisCursor())
	{
		VECTOR center = VGet(_pos.x, _pos.y - 330, 0.0f);
		MyDrawCenterGraph(mView, center, _cgLockOn);

	}

	if(_debugViewCollision != 0)
	{
		// エネミーの当たり判定描画
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
		{
			// エネミーの当たり判定矩形（例: GetHitRectFromEnemy()があれば使う。なければ直接計算）
			MYRECT rc;
			rc.x = static_cast<int>(_pos.x + _rect.x);
			rc.y = static_cast<int>(_pos.y + _rect.y);
			rc.w = _rect.w;
			rc.h = _rect.h;
			MyDrawBox(mView, rc.x, rc.y, rc.x + rc.w, rc.y + rc.h, GetColor(0, 255, 0), TRUE);
		}
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

		// モーション側の当たり判定描画
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
		{
			int tblColor[] =
			{
				0,
				static_cast<int>(GetColor(255,0,0)),
				static_cast<int>(GetColor(0,0,255)),
				static_cast<int>(GetColor(255,0,255)),
			};
			int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);
			for (int ii = 0; ii < CHARA_HITRECT_NUM; ii++)
			{
				int type = tblFrame[frameId].hit[ii].type;
				if(type != PLAYER_HITRECT_TYPE_NONE)
				{
					MYRECT rc = GetHitRectFromFrame(
						frameId,
						ii,
						static_cast<int>(_pos.x),
						static_cast<int>(_pos.y),
						tblMotion[_motId].mirror_lr
					);
					MyDrawBox(mView, rc.x, rc.y, rc.x + rc.w, rc.y + rc.h, tblColor[type], TRUE);
				}
			}
		}
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
}