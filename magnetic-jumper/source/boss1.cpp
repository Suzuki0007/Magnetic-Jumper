#include "boss1.h"
#include "framedata.h"	
#include "motiondata.h"
#include "bossbullet.h"
#include "scenegamemain.h"
#include "gamemain.h"
#include "mydraw.h"

// コンストラクタ
Boss1::Boss1(SceneGameMain* scene) : BossBase(), _scenegamemain(scene)
{
	_pos = VGet(0, 0, 0);
	_rect = { -50, -430, 100, 200 };
	_maxhp = 3;
	_hp = _maxhp;
	_arrow = 1;
	_arrowCnt = 180;
	_motId = PT_BOSS_R_IDLE;
	_deathcnt = false;
	_animcnt = 0;
	_motcnt = 0;
	_gravity = 0;
	_use = true;
	_isCursor = 0;
	_isMoving = true;

	LoadDivGraph("res/boss/boss_wait.png", 41, 41, 1, 640, 576, &_cgBoss[PT_BOSS_IDLE]);
	LoadDivGraph("res/boss/boss_move_side.png", 50, 50, 1, 640, 576, &_cgBoss[PT_BOSS_MOVE_SIDE]);
	LoadDivGraph("res/boss/boss_slash4.png", 49, 49, 1, 640, 576, &_cgBoss[PT_BOSS_SLASH]);
	LoadDivGraph("res/boss/boss_damaged.png", 23, 23, 1, 640, 576, &_cgBoss[PT_BOSS_DAMAGE]);

	_voicedeath = new SoundItemOneShot("res/voice/boss/Boss_dead.wav", "boss_death");
	_seDamage = new SoundItemSE("res/se/enemybom.mp3", "enemy_damage");
}

// デストラクタ
Boss1::~Boss1()
{

}


void Boss1::SetBoss1Damage()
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
void Boss1::Input()
{
	// 開発用
	if(gPad._trg & PAD_INPUT_4)
	{	// [a]キーでコリジョン表示切替
		_debugViewCollision = 1 - _debugViewCollision;	// 0と1を入れ替える
	}
}

// 計算
void Boss1::Process()
{
	if(_isdamage)
	{
		if(--_isdamagecnt <= 0) _isdamage = false;
	}

	if(!_isdeath)
	{
		const float moveSpeed = 2.0f; // 1フレームの移動量（調整可）

		// 移動
		_pos.x += moveSpeed * _arrow;

		// カウントダウン
		_arrowCnt--;
		if(_arrowCnt <= 0)
		{
			_arrow *= -1;         // 向きを反転
			_arrowCnt = 180;      // 3秒ごとに切り替え
			// モーションも向きに合わせて切り替え
			if(_arrow < 0) ChangeMotion(PT_BOSS_L_IDLE);
			else ChangeMotion(PT_BOSS_R_IDLE);
		}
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

		_voicedeath->Play(); // 死亡音再生
		_seDamage->Play(); // 死亡音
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
	case PT_BOSS_R_MOVE_SIDE:
	case PT_BOSS_L_MOVE_SIDE:
		motChg = -1;
		break;
	case PT_BOSS_R_SLASH:
	case PT_BOSS_L_SLASH:
		motChg = -1;
		break;
	case PT_BOSS_R_DAMAGE:
	case PT_BOSS_L_DAMAGE:
		motChg = -1;
		break;
	}

	if((_motId == PT_BOSS_L_SLASH || _motId == PT_BOSS_R_SLASH))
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
				case CHARA_MOTION_CMD_BOSSSTRIKEEFFECT:
				{	
					int chrId = tblMotion[_motId].item[_motcnt].frameCnt;
					int sub_x = tblMotion[_motId].item[_motcnt].mx;
					int sub_y = tblMotion[_motId].item[_motcnt].my;
					if(!_isdeath && _use)
					{
						_scenegamemain->AddBossStrikeEffect(
							VGet(static_cast<float>(_pos.x + sub_x), static_cast<float>(_pos.y + sub_y), 0.0f),
							_arrow,
							chrId
						);
					}
					_motcnt++;
					break;
				}
				case CHARA_MOTION_CMD_VOICE:
				{
					int motion = tblMotion[_motId].item[_motcnt].frameCnt;
					switch (motion)
					{
					case BOSS_VOICE_ATTACK:
					{
						_voicestrike->Play();
						break;
					}
					break;
					}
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

void Boss1::Draw(MATRIX mView)
{
	// ダメージで点滅している間は描かない処理（点滅のタイミングで描画をスキップする）
	if(_isdamage && (_isdamagecnt / 4) % 2 == 0)             // ダメージ中で、点滅の表示タイミングなら
	{
		return;                                            // 何も描かないで戻る
	}
	int x, y;                                              // 描画位置を入れる箱を用意している
	int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId); // 今つかうアニメの「絵」番号を探す
	int cgId = tblFrame[frameId].cgId;                     // その絵が使う画像IDを調べる

	// 画像の左右反転フラグによって描き方を変えるよ
	if(tblMotion[_motId].mirror_lr == 0)                   // 反転なしのとき（普通に描く）
	{
		x = static_cast<int>(_pos.x - tblFrame[frameId].cx); // 描画する画像の左上Xを計算している
		y = static_cast<int>(_pos.y - tblFrame[frameId].cy); // 描画する画像の左上Yを計算している
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f); // 描く場所をベクトルにしてる
		world.x += tblFrame[frameId].w / 2;                 // 画像の中心に合わせるために調整してる（X）
		world.y += tblFrame[frameId].h / 2;                 // 画像の中心に合わせるために調整してる（Y）
		MyDrawModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgBoss[cgId]); // 画像を普通に描画する
	}

	else                                                   // 反転ありのとき（左右をひっくり返して描く）
	{
		x = static_cast<int>(_pos.x) - (tblFrame[frameId].w - tblFrame[frameId].cx); // 反転時の左上Xを計算してる
		y = static_cast<int>(_pos.y) - tblFrame[frameId].cy; // 左上Yを計算してるよ（反転でも同じ）
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f); // 描く場所をベクトルにする
		world.x += tblFrame[frameId].w / 2;                 // 中心に合わせる（X）
		world.y += tblFrame[frameId].h / 2;                 // 中心に合わせる（Y）
		MyDrawTurnModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgBoss[cgId]); // 反転して画像を描く
	}

	// ロックオン（狙われている）表示。プレイヤーがターゲットしていたら上に印を出す
	if(GetisCursor())                                      // ロックオンがついているか調べる
	{
		VECTOR center = VGet(_pos.x, _pos.y - 330, 0.0f); // ボスの上の方（少し離して）に印を置く座標を作る
		MyDrawCenterGraph(mView, center, _cgLockOn);     // ロックオン画像を中心位置で描く

	}

	
}