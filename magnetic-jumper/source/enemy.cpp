#include "enemy.h"
#include "DxLib.h"
#include "mydraw.h"
#include "framedata.h"
#include "gamemain.h"
#include "motiondata.h"

// コンストラクタ
Enemy::Enemy(SceneGameMain* scene) : EnemyBase(), _sceneGameMain(scene)
{
	_pos = VGet(0, 0, 0);																			// 座標
	_rect = { -60, -230, 80, 150 };																	// 当たり判定矩形
	_serchCircle = { 0, 0, 300 };																	// 探索円の初期化
	_arrow = 1;																						// 向き
	_maxhp = 1;																						// 最大体力
	_hp = _maxhp;																					// 現在の体力
	_motId = PT_ENEMY1_L_RUN;																		// モーションID
	_animcnt = 0;																					// アニメーションカウント
	_motcnt = 0;																					// モーションカウント
	_gravity = 0;																					// 重力
	_use = true;																					// 使用中かどうか
	_arrowCnt = 180;																				// 向きのカウント
	_isdeath = false;																				// 死亡したかどうか
	_deathcnt = 0;																					// 死亡タイマー
	_isCursor = false;																				// カーソルがオンかどうか
	_isAttacking = false;																			// 攻撃中かどうか
	_isMoving = true;																				// 移動中かどうか
	_request_turn = false;																			// 方向転換
	_blink_threshold = 60;																			// 点滅開始までの残りフレーム数
	_blink_interval = 6;																			// 点滅の速度
	_visible = true;																				// 描画するか

	LoadDivGraph("res/enemy/enemy1_wait.png", 51, 51, 1, 384, 320, &_cgEnemy[PT_ENEMY_IDLE]);		// 待機モーション
	LoadDivGraph("res/enemy/enemy1_attack.png", 76, 76, 1, 384, 320, &_cgEnemy[PT_ENEMY_ATTACK]);	// 攻撃モーション
	_seAttack = new SoundItemSE("res/se/SE_enemy_attack.wav", "enemy_attack");						// 攻撃音
	_seDamage = new SoundItemSE("res/se/enemybom.mp3", "enemy_damage");								// ダメージ音
}

// デストラクタ
Enemy::~Enemy()
{
	// 何もしない
}

// 入力処理
void Enemy::Input()
{
	// 何もしない
}

// 計算処理
void Enemy::Process()
{
	// HPが0以下になったら死亡処理を行う
	if(!_isdeath && _hp <= 0)																							// 死んで無いもしくはHPが0以下になったら
	{
		_isdeath = true;																								// 死亡する
		_deathcnt = 180;																								// 死亡カウント
		_use = false;																									// 使用しない
		ChangeMotion(PT_ENEMY1_R_RUN);																					// 待機モーションにする
		_motcnt = 0;																									// モーションカウントをリセットする
		_animcnt = 0;																									// アニメーションカウントリセット
		_isAttacking = false;																							// 攻撃しない
		_isMoving = false;																								// 動かないようにする

		_seDamage->Play();																								// 死亡音

		int effectMot;																									// エフェクトモーションID
		// エフェクトを向きによって発生させる
		if(_arrow >= 0)																									// 右向きなら
		{
			effectMot = PT_EFFECT_R_BOMB;																				// 右向き死亡エフェクト
		}
		else																											// 左向きなら
		{
			effectMot = PT_EFFECT_L_BOMB;																				// 左向き死亡エフェクト
		}

		_sceneGameMain->AddEnemyDeathEffect(VGet(_pos.x, _pos.y, 0.0f), _arrow, effectMot);								// エフェクト発生
	}

	// 死亡カウントを進める
	if(_isdeath && _deathcnt > 0)																						// 死亡状態でタイマーが残っている場合
	{
		_deathcnt--;																									// カウントダウン
	}

	// カウントが0になったら復活する
	if(_isdeath && _deathcnt == 0)																						// デスタイマーが0になったら復活
	{
		_isdeath = false;																								// 死亡しない
		_hp = _maxhp;																									// HPをリセット
		_use = true;																									// 使用する
		_isAttacking = false;																							// 攻撃しない
		_isMoving = true;																								// 移動可能にする
		_request_turn = false;																							// 方向転換フラグリセット
		_motcnt = 0;																									// モーションカウントリセット
		_animcnt = 0;																									// アニメーションカウントリセット
		// 向きに応じて走りモーションに戻す
		if(_arrow > 0)																									// 右向きなら	
		{
			ChangeMotion(PT_ENEMY1_R_RUN);																				// 右走りモーションに変更
		}
		else																											// 左向きなら
		{
			ChangeMotion(PT_ENEMY1_L_RUN);																				// 左走りモーションに変更
		}
		_arrowCnt = 180;																								// 向きのカウントリセット
	}
	
	// 死亡状態なら何もしない
	if(_isdeath)																										// 死亡状態なら
	{
		return;																											// 何もしない
	}

	int motChg = -1;																									// モーション変更

	// 移動処理
	switch(_motId)																										// 現在のモーションID
	{
		case PT_ENEMY1_R_RUN:																							// 右向きの歩きモーション
		case PT_ENEMY1_L_RUN:																							// 左向きの歩きモーション
		{
			int mx = 0;																									// 移動量
			int speed = 2;																								// 移動速度
			mx = _arrow * speed;																						// 移動量を計算

			// 移動してみる
			_pos.x += static_cast<float>(mx);																			// 移動量を増やす
			
			// 向きを変更する
			if(!_isdeath && !_isAttacking && _isMoving)																	// 死亡しておらず、攻撃中でなく、移動可能なら
			{
				// 方向転換のカウントを進める
				if(_arrowCnt > 0)																						// カウントが0より大きいなら
				{
					_arrowCnt--;																						// カウントダウン
					// カウントが0になったら方向転換をする
					if(_arrowCnt <= 0)																					// カウントが0になったら
					{
						_arrowCnt = 0;																					// カウントを0にする
						_request_turn = true;																			// 方向転換をする
					}
				}
			}
			break;
		}
		case PT_ENEMY1_R_ATTACK:																						// 右向きの攻撃モーション
		case PT_ENEMY1_L_ATTACK:																						// 左向きの攻撃モーション
		{
			motChg = -1;																								// モーション変更なし
			break;
		}
	}


	// 攻撃状態の管理
	if((_motId == PT_ENEMY1_L_ATTACK || _motId == PT_ENEMY1_R_ATTACK))													// 攻撃モーション中なら
	{
		// 攻撃モーション中なら攻撃フラグを立てる。
		if(!_isAttacking)																								// 攻撃中でなければ
		{
			_isAttacking = true;																						// 攻撃中にする
		}
	}
	else																												// 攻撃モーションでなければ
	{
		// 攻撃モーションから歩きモーションへ。
		if(_isAttacking)																								// 攻撃中であれば
		{
			_isAttacking = false;																						// 攻撃終了にする
			_isMoving = true;																							// 移動可能にする
			// 攻撃終了後は歩きモーションへ
			if(_motId != PT_ENEMY1_L_RUN && _motId != PT_ENEMY1_R_RUN)													// 歩きモーションでなければ
			{
				// 向きに応じて歩きモーションへ変更
				if(_arrow > 0)																							// 右向きなら
				{
					ChangeMotion(PT_ENEMY1_R_RUN);																		// 右歩きモーションへ
				}
				else																									// 左向きなら
				{
					ChangeMotion(PT_ENEMY1_L_RUN);																		// 左歩きモーションへ
				}
			}
		}
		else																											// 攻撃していないなら移動フラグを立てる
		{
			// 動いていなければ移動する
			if(!_isMoving)																								// 動いていなければ
			{
				_isMoving = true;																						// 移動フラグを立てる
			}
		}
	}

	// モーションは変更されないか？
	if(motChg == -1 || motChg == _motId)																				// 変更されないなら
	{
		int mx, my;
		mx = tblMotion[_motId].item[_motcnt].mx;																		// 移動量X
		my = tblMotion[_motId].item[_motcnt].my;																		// 移動量Y

		// 移動してみる
		_pos.x += static_cast<float>(mx);																				// X軸の移動量を増やす
		_pos.y += static_cast<float>(my);																				// Y軸の移動量を増やす

		_animcnt++;																										// アニメーションカウントを進める

		// モーションの今のフレームは終了したか？
		if(tblMotion[_motId].item[_motcnt].frameCnt <= _animcnt)														// フレーム終了したら
		{
			_motcnt++;																									// モーションカウントを進める
			_animcnt = 0;																								// アニメーションカウントをリセット

			int loop = 1;																								// ループ用
			while(loop == 1)																							// コマンド処理
			{
				// コマンド処理
				switch(tblMotion[_motId].item[_motcnt].frameId)															// フレームIDで分岐
				{
					case CHARA_MOTION_CMD_LOOP:																			// モーションループ
					{
						int motionIndex = tblMotion[_motId].item[_motcnt].frameCnt;										// ループ先のモーション
						_motcnt = motionIndex;																			// モーションカウントを変更
						break;
					}
					case CHARA_MOTION_CMD_MOTION:																		// モーション変更
					{
						int motionId = tblMotion[_motId].item[_motcnt].frameCnt;										// 変更先のモーションID
						ChangeMotion(motionId);																			// モーション変更
						loop = 0;																						// ループ終了
						break;
					}
					case CHARA_MOTION_CMD_SE:																			// 効果音再生
					{
						// 効果音再生
						if(!_isdeath && _use)																			// 死亡しておらず、使用中なら
						{
							int seId = tblMotion[_motId].item[_motcnt].frameCnt;										// 効果音IDを取得
							// 効果音再生
							switch (seId)																				// 効果音IDで分岐
							{
								case ENEMY_SE_ATTACK:																	// エネミー攻撃SE
								{
									_seAttack->Play();																	// 攻撃音再生
									break;
								}
							}
						}
						_motcnt++;																						// モーションカウントを進める
						break;
					}
					case CHARA_MOTION_CMD_ENEMYSLASHEFFECT:																// エネミースラッシュエフェクト発生
					{
						int chrId = tblMotion[_motId].item[_motcnt].frameCnt;											// エフェクトのモーションID
						int sub_x = tblMotion[_motId].item[_motcnt].mx;													// エフェクトのX軸
						int sub_y = tblMotion[_motId].item[_motcnt].my;													// エフェクトのY軸
						// エフェクト発生
						if(!_isdeath && _use)																			// 死亡しておらず、使用中なら
						{
							_sceneGameMain->AddEnemySlashEffect(
								VGet(static_cast<float>(_pos.x + sub_x), static_cast<float>(_pos.y + sub_y), 0.0f),		// エフェクト発生位置
								_arrow,																					// 向き
								chrId																					// モーションID
							);																							// エフェクト発生
						}
						_motcnt++;																						// モーションカウントを進める
						break;
					}
					default:																							// デフォルト
					{
						loop = 0;																						// ループ終了
					}
				}
			}
			// モーションカウントが最後まで来たか？
			if(_request_turn)																							// 方向転換するなら
			{
				if(_motId == PT_ENEMY1_L_RUN || _motId == PT_ENEMY1_R_RUN)												// 歩きモーションなら
				{
					_arrow = -_arrow;																					// 向きを反転
					// 向きに応じて歩きモーションへ変更
					if(_arrow > 0)																						// 右向きなら
					{
						motChg = PT_ENEMY1_L_RUN;																		// 左歩きモーションへ
					}
					else																								// 左向きなら
					{
						motChg = PT_ENEMY1_R_RUN;																		// 右歩きモーションへ
					}
					_request_turn = false;																				// 方向転換をしない
					_arrowCnt = 180;																					// タイマー再セット
				}
			}
		}
	}

	// モーションは変更されるか？
	if(motChg != -1 && motChg != _motId)																				// 変更されるなら
	{
		ChangeMotion(motChg);																							// 今と別のモーションに変更
	}
}

// 描画処理
void Enemy::Draw(MATRIX mView)
{
	// 使用中でなく、死亡状態でもないなら何もしない
	if(!_use && !_isdeath)																						// 使用中でなく、死亡状態でもないなら
	{
		return;																									// 何もしない
	}

	int x, y;
	int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);											// フレームIDを取得
	int cgId = tblFrame[frameId].cgId;																			// 画像IDを取得

	VECTOR center = VGet(0.0f, 0.0f, 0.0f);																		// 中心座標

	// 死亡状態なら点滅処理
	if(_isdeath)																								// 死亡状態なら
	{
		// 点滅処理
		if(_deathcnt > _blink_threshold)																		// 点滅開始前なら
		{
			_visible = false;																					// 描画しない
		}
		else if(_deathcnt > 0)																					// 点滅中なら
		{
			_visible = ((_deathcnt / _blink_interval) % 2) == 0;												// 点滅処理
		}
		else																									// 復活済みなら
		{
			_visible = true;																					// 描画する
		}
	}

	// 描画しない場合はここで終了
	if(!_visible)																								// 描画しなかったら
	{
		return;																									// 何もしない
	}
	
	// 描画処理
	if(tblMotion[_motId].mirror_lr == 0)																		// 左右反転しない場合
	{
		x = static_cast<int>(_pos.x - tblFrame[frameId].cx);													// 描画位置X座標を計算
		y = static_cast<int>(_pos.y - tblFrame[frameId].cy);													// 描画位置Y座標を計算
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);								// ワールド座標を計算
		world.x += tblFrame[frameId].w / 2;																		// 中心座標を計算
		world.y += tblFrame[frameId].h / 2;																		// 中心座標を計算
		MyDrawModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgEnemy[cgId]);		// 描画
		center = world;																							// 中心座標を保存
	}
	else																										// 右左反転するなら
	{
		x = static_cast<int>(_pos.x) - (tblFrame[frameId].w - tblFrame[frameId].cx);							// 描画位置X座標を計算
		y = static_cast<int>(_pos.y) - tblFrame[frameId].cy;													// 描画位置Y座標を計算
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);								// ワールド座標を計算
		world.x += tblFrame[frameId].w / 2;																		// 中心座標を計算
		world.y += tblFrame[frameId].h / 2;																		// 中心座標を計算
		MyDrawTurnModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgEnemy[cgId]);	// 描画
		center = world;																							// 中心座標を保存
	}

	// ロックオンカーソルや当たり判定枠は点滅中/消えている間は表示しない
	if(GetisCursor())																							// カーソルが乗っているなら
	{
		MyDrawCenterGraph(mView, center, _cgLockOn);															// ロックオンカーソルを描画
	}
}