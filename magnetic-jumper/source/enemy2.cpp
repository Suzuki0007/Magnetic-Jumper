#include "enemy2.h"
#include "DxLib.h"
#include "mydraw.h"
#include "gamemain.h"
#include "framedata.h"
#include "motiondata.h"
#include "bullet.h"
#include <cmath>

// コンストラクタ
Enemy2::Enemy2(SceneGameMain* scene) : EnemyBase(), _scenegamemain(scene)
{
	_pos = VGet(0, 0, 0);																					// 座標
	_rect = { -70, -130, 180, 80 };																			// 当たり判定矩形
	_serchCircle = { 0, 0, 300 };																			// 探索円
	_maxhp = 1;																								// 最大体力
	_hp = _maxhp;																							// 現在の体力
	_arrow = 1;																								// 向き
	_motId = PT_ENEMY2_R_IDLE;																				// モーションID
	_animcnt = 0;																							// アニメーションカウント
	_motcnt = 0;																							// モーションカウント
	_gravity = 0;																							// 重力
	_use = true;																							// 使用中かどうか
	_isAttacking = false;																					// 攻撃中かどうか
	_isdeath = false;																						// 死亡したかどうか
	_deathcnt = 0;																							// 死亡カウント
	_blink_threshold = 60;																					// 点滅開始までの残りフレーム数
	_blink_interval = 6;																					// 点滅の速度
	_visible = true;																						// 描画するか
	_waitTimerMax = 180;																					// 最大待機時間
	_waitTimer = 0;																							// 待機時間のカウント
	_dirX = 1.0f;																							// X方向ベクトル
	_dirY = 0.0f;																							// Y方向ベクトル

	LoadDivGraph("res/enemy2/enemy2_wait.png", 32, 32, 1, 320, 180, &_cgEnemy[PT_ENEMY2_IDLE]);				// 待機モーション
	LoadDivGraph("res/enemy2/enemy2_attack.png", 100, 100, 1, 320, 180, &_cgEnemy[PT_ENEMY2_ATTACK]);		// 攻撃モーション

	_seAttack = new SoundItemSE("res/se/EN2_Attack.mp3", "enemy_attack");									// 攻撃音
	_seDamage = new SoundItemSE("res/se/enemybom.mp3", "enemy_damage");										// ダメージ音
}

// デストラクタ
Enemy2::~Enemy2()
{
	// 何もしない
}

// 入力処理
void Enemy2::Input()
{
	// 何もしない
}

// 計算処理
void Enemy2::Process()
{
	// 待機時間カウントを進める
	if(_waitTimer > 0)																				// 待機時間カウンタが0より大きい場合
	{
		_waitTimer--;																				// カウントダウン
	}

	// 死亡判定
	if(!_isdeath && _hp <= 0)																		// 死亡しておらず、HPが0以下になったら
	{
		_isdeath = true;																			// 死亡する
		_deathcnt = 180;																			// 死亡カウントを設定
		_use = false;																				// 使用しない
		ChangeMotion(PT_ENEMY2_R_IDLE);																// 待機モーションにする
		_motcnt = 0;																				// モーションカウントをリセット
		_animcnt = 0;																				// アニメーションカウントをリセット
		_isAttacking = false;																		// 攻撃しない
		_isMoving = false;																			// 移動しない

		_seDamage->Play();																			// ダメージ音再生
		int effectMot;																				// エフェクトモーションID
		// 死亡エフェクトを追加
		if(_arrow >= 0)																				// 右向きの場合
		{
			effectMot = PT_EFFECT_R_BOMB;															// 右向きにする
		}
		else																						// 左向きの場合
		{
			effectMot = PT_EFFECT_L_BOMB;															//  左向きにする
		}
		_scenegamemain->AddEnemyDeathEffect(VGet(_pos.x, _pos.y, 0.0f), _arrow, effectMot);			// エネミーの死亡エフェクト追加
	}

	// 死亡状態でタイマーが残っている場合
	if(_isdeath && _deathcnt > 0)																	// デスタイマーが0より大きかったら
	{
		_deathcnt--;																				// 死亡カウントダウン
	}

	// 死亡カウントが0になったら復活
	if(_isdeath && _deathcnt == 0)																	// 死亡カウントが0になったら
	{
		_isdeath = false;																			// 復活する
		_hp = _maxhp;																				// HPをリセット
		_use = true;																				// 使用する
		_isAttacking = false;																		// 攻撃しない
		_isMoving = true;																			// 移動する
		_motcnt = 0;																				// モーションカウントをリセット
		_animcnt = 0;																				// アニメーションカウントをリセット
		// 向きに応じて走りモーションに戻す
		if(_arrow > 0)																				// 右向きの場合
		{
			ChangeMotion(PT_ENEMY2_R_IDLE);															// 右向きの走るモーションにする
		}
		else																						// 左向きの場合
		{
			ChangeMotion(PT_ENEMY2_L_IDLE);															// 左向きの走るモーションにする
		}
	}

	// 死亡状態なら何もしない
	if(_isdeath)																					// 死亡状態なら
	{
		return;																						// 処理終了
	}
	
	int motChg = -1;																				// モーション
	// モーション変更
	switch(_motId)																					// モーションの分岐
	{
		case PT_ENEMY2_R_IDLE:																		// 右向きの待機モーション
		case PT_ENEMY2_L_IDLE:																		// 左向きの待機モーション
		{
			motChg = -1;																			// 変更なし
			break;
		}
		case PT_ENEMY2_R_ATTACK:																	// 右向きの攻撃モーション
		case PT_ENEMY2_L_ATTACK:																	// 左向きの攻撃モーション
		{
			motChg = -1;																			// 変更なし
			break;
		}
	}

	// 攻撃モーション中か？
	if((_motId == PT_ENEMY2_L_ATTACK || _motId == PT_ENEMY2_R_ATTACK))								// 攻撃モーション中なら
	{
		// 攻撃モーション中だったら攻撃する
		if(!_isAttacking)																			// 攻撃していなかったら
		{
			_isAttacking = true;																	// 攻撃する
		}
	}
	else																							// 攻撃モーション中でなければ
	{
		// 攻撃モーションが終了したら攻撃しない
		if(_isAttacking)																			// 攻撃中だったら
		{
			_isAttacking = false;																	// 攻撃しない
			_dirX = 1.0f;																			// X方向ベクトルをリセット
			_dirY = 0.0f;																			// Y方向ベクトルをリセット
			// 攻撃終了後は走るモーションへ
			if(_motId != PT_ENEMY2_L_IDLE && _motId != PT_ENEMY2_R_IDLE)							// 待機モーションでなければ
			{
				// 向きに応じて走るモーションへ
				if(_arrow > 0)																		// 右向きの場合
				{
					ChangeMotion(PT_ENEMY2_R_IDLE);													// 右向きの待機モーションにする
				}
				else																				// 左向きの場合
				{
					ChangeMotion(PT_ENEMY2_L_IDLE);													//  左向きの待機モーションにする
				}
			}
		}
	}

	// モーションは変更されないか？
	if(motChg == -1 || motChg == _motId)															// 変更されない場合
	{
		int mx, my;
		mx = tblMotion[_motId].item[_motcnt].mx;													// 移動量X
		my = tblMotion[_motId].item[_motcnt].my;													// 移動量Y
		_pos.x += static_cast<float>(mx);															// 座標Xに移動量Xを増やす
		_pos.y += static_cast<float>(my);															//	座標Yに移動量Yを増やす

		_animcnt++;																					// アニメーションカウントを進める
		// モーションの今のフレームは終了したか？
		if(tblMotion[_motId].item[_motcnt].frameCnt <= _animcnt)									// フレームカウントを超えたら
		{
			_motcnt++;																				// モーションカウントを進める
			_animcnt = 0;																			// アニメーションカウントをリセット

			int loop = 1;																			// ループ用
			// コマンド処理ループ
			while(loop == 1)																		// コマンド処理ループ
			{
				// コマンド分岐
				switch(tblMotion[_motId].item[_motcnt].frameId)										// フレームIDで分岐
				{
					case CHARA_MOTION_CMD_LOOP:															// モーションループ
					{	
						int motionIndex = tblMotion[_motId].item[_motcnt].frameCnt;						// ループ先のモーション
						_motcnt = motionIndex;															// モーションカウントをループ先に変更
						break;
					}
					case CHARA_MOTION_CMD_MOTION:														// モーション変更
					{	
						int motionId = tblMotion[_motId].item[_motcnt].frameCnt;						// 変更先のモーションID
						ChangeMotion(motionId);															// モーション変更
						loop = 0;																		// ループ終了
						break;
					}
					case CHARA_MOTION_CMD_SE:															// SE再生
					{
						int seId = tblMotion[_motId].item[_motcnt].frameCnt;							// 再生するSE
						// SE再生
						switch(seId)																	// 分岐
						{
							case ENEMY_SE_ATTACK:														// エネミー攻撃SE
							{
								_seAttack->Play();														// 攻撃音再生
								break;
							}
						}
						_motcnt++;																		// モーションカウントを進める
						break;
					}
					case CHARA_MOTION_CMD_BULLET:														// 弾を撃つ
					{	
						int chrId = tblMotion[_motId].item[_motcnt].frameCnt;							// モーションのフレームカウント
						int sub_x = tblMotion[_motId].item[_motcnt].mx;									// 弾の出現位置X
						int sub_y = tblMotion[_motId].item[_motcnt].my;									// 弾の出現位置Y
						// 弾を生成して発射
						if((_dirX != 0.0f || _dirY != 0.0f))											// 方向ベクトルが有効な場合
						{
							Bullet* bullet = new Bullet();												// 弾の生成
							int muzzleOffX;																// 発射位置X
							// 発射位置X
							if(_arrow > 0)																// 右向きの場合
							{
								muzzleOffX = 60;
							}
							else																		// 左向きの場合
							{
								muzzleOffX = -60;
							}
							int muzzleOffY = -110;														// 発射位置Y

							VECTOR spawn = VGet(
								_pos.x + sub_x + static_cast<float>(muzzleOffX),						// 発射位置X
								_pos.y + sub_y + static_cast<float>(muzzleOffY),						// 発射位置Y
								0.0f);																	// 発射位置Z

							bullet->SetPos(spawn);														// 弾の位置設定
							bullet->SetDirection(_dirX, _dirY);											// 方向ベクトル設定
							bullet->SetUseDirection(true);												// 方向ベクトルをする
							bullet->SetUse(true);														// 弾を使用する

							_scenegamemain->AddEnemyBullet(bullet);										// エネミーの弾追加
						}
						_motcnt++;																		// モーションカウントを進める
						break;
					}
					case CHARA_MOTION_CMD_SETCT:														// 撃った後の待機時間
					{	
						_waitTimer = _waitTimerMax;														// 待機時間をセット
						_motcnt++;																		// モーションカウントを進める
						break;
					}
					default:																			// デフォルト
					{
						loop = 0;																		// ループ終了
					}
				}
			}
		}
	}

	// モーションは変更されるか？
	if(motChg != -1 && motChg != _motId)																// 変更される場合
	{
		ChangeMotion(motChg);																			// モーション変更
	}
}

// 描画処理
void Enemy2::Draw(MATRIX mView)
{
	// 使用中でなく、かつ死亡状態でもない場合は描画しない
	if(!_use && !_isdeath)																						// 使用中でなく、かつ死亡していなかったら
	{
		return;																									// 処理終了
	}

	int x, y;
	int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);											// フレームID
	int cgId = tblFrame[frameId].cgId;																			// 画像ID
	VECTOR center = VGet(0.0f, 0.0f, 0.0f);																		// 中心座標

	// 死亡状態なら描画しないもしくは点滅処理
	if(_isdeath)																								// 死亡状態なら
	{
		// 死亡カウントに応じて点滅処理
		if(_deathcnt > _blink_threshold)																		// 死亡カウントが60を超えていたら
		{
			_visible = false;																					// 描画しない
		}
		else if(_deathcnt > 0)																					// 死亡カウントが0より大きかったら
		{
			_visible = ((_deathcnt / _blink_interval) % 2) == 0;												// 点滅処理
		}
		else																									// 0になったら表示する
		{
			_visible = true;																					// 描画する
		}
	}

	// 描画しない場合は処理終了
	if(!_visible)																								// 描画しなかったら
	{
		return;																									// 処理終了
	}

	// 画像の描画
	if(tblMotion[_motId].mirror_lr == 1)																		// 右向きの場合
	{
		x = static_cast<int>(_pos.x - tblFrame[frameId].cx);													// X座標
		y = static_cast<int>(_pos.y - tblFrame[frameId].cy);													// Y座標
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);								// ワールド座標
		world.x += tblFrame[frameId].w / 2;																		// 中心座標を計算
		world.y += tblFrame[frameId].h / 2;																		// 中心座標を計算
		float dirX = _dirX;																						// X方向ベクトル
		float dirY = _dirY;																						// Y方向ベクトル
		float angle = 0.0f;																						// 角度
		// 方向ベクトルが有効な場合は角度を計算
		if(std::fabs(dirX) < 1e-6f || std::fabs(dirY) < 1e-6f)													//  方向ベクトルが有効な場合(0.000001未満でない場合)
		{
			angle = std::atan2(dirY, dirX);																		// 角度を計算
		}
		MyDrawModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgEnemy[cgId]);		// 描画
		center = world;																							// 中心座標をセット
	}
	else																										// 左向きの場合
	{
		x = static_cast<int>(_pos.x) - (tblFrame[frameId].w - tblFrame[frameId].cx);							// X座標
		y = static_cast<int>(_pos.y) - tblFrame[frameId].cy;													// Y座標
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);								// ワールド座標
		world.x += tblFrame[frameId].w / 2;																		// 中心座標を計算
		world.y += tblFrame[frameId].h / 2;																		// 中心座標を計算
		float dirX = _dirX;																						// X方向ベクトル
		float dirY = _dirY;																						// Y方向ベクトル
		float angle = 0.0f;																						// 角度
		// 方向ベクトルが有効な場合は角度を計算
		if(std::fabs(dirX) < 1e-6f || std::fabs(dirY) < 1e-6f)													//  方向ベクトルが有効な場合(0.000001未満でない場合)
		{
			angle = std::atan2(dirY, dirX);																		// 角度を計算
		}
		MyDrawTurnModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgEnemy[cgId]);	// 描画
		center = world;																							// 中心座標をセット
	}
	// ロックオンカーソル
	if(GetisCursor())																							// カーソルが乗っていたら
	{
		MyDrawCenterGraph(mView, center, _cgLockOn);															// 描画
	}
}