#include "enemy1nomove.h"
#include "DxLib.h"
#include "mydraw.h"
#include "framedata.h"
#include "gamemain.h"
#include "motiondata.h"

//コンストラクタ
Enemy1NoMove::Enemy1NoMove(SceneGameMain* scenegamemain) : EnemyBase(), _scenegamemain(scenegamemain)
{
	_pos = VGet(0, 0, 0);																					// 座標
	_rect = { -60, -230, 80, 150 };																			// 当たり判定矩形
	_arrow = 1;																								// 向き
	_maxhp = 1;																								// 最大体力
	_hp = _maxhp;																							// 現在の体力
	_motId = PT_ENEMY1_L_RUN;																				// モーションID
	_animcnt = 0;																							// アニメーションカウント
	_motcnt = 0;																							// モーションカウント
	_gravity = 0;																							// 重力
	_use = true;																							// 使用中かどうか
	_isdeath = false;																						// 死亡したかどうか
	_deathcnt = 0;																							// 死亡時のカウント
	_isCursor = false;																						// カーソルをオンにするか
	_blink_threshold = 60;																					// 点滅開始までの残りフレーム数
	_blink_interval = 6;																					// 点滅の速度
	_visible = true;																						// 描画するか

	LoadDivGraph("res/enemy/enemy1_wait.png", 51, 51, 1, 384, 320, &_cgEnemy[PT_ENEMY_IDLE]);				// 待機モーション
	LoadDivGraph("res/enemy/enemy1_attack.png", 76, 76, 1, 384, 320, &_cgEnemy[PT_ENEMY_ATTACK]);			// 攻撃モーション
	_seAttack = new SoundItemSE("res/se/SE_enemy_attack.wav", "enemy_attack");								// エネミー攻撃音
	_seDamage = new SoundItemSE("res/se/enemybom.mp3", "enemy_damage");										// エネミーダメージ音
	_seCursor = new SoundItemSE("res/se/Lockon.mp3", "enemy_lockon");										// ロックオン音
}

//デストラクタ
Enemy1NoMove::~Enemy1NoMove()
{
	// サウンドを削除
	// 攻撃音
	if(_seAttack)						// 攻撃音があれば
	{
		_seAttack->Stop();				// 停止
	}
	// ダメージ音
	if(_seDamage)						// ダメージ音があれば
	{
		_seDamage->Stop();				// 停止
	}
	// ロックオン音
	if(_seCursor)						// ロックオン音があれば
	{
		_seCursor->Stop();				// 停止
	}
}

//入力処理
void Enemy1NoMove::Input()
{
	// 何もしない
}

//計算処理
void Enemy1NoMove::Process()
{
	// 死んでいないかつHPが0以下になったら死亡処理へ
	if(!_isdeath && _hp <= 0)																								// 死亡していないかつHPが0以下だったら
	{
		_isdeath = true;																									// 死亡する
		_deathcnt = 180;																									// 復活までのカウント
		_use = false;																										// 使用しない
		ChangeMotion(PT_ENEMY1_R_RUN);																						// 待機モーションにする
		_motcnt = 0;																										// モーションカウントをリセット
		_animcnt = 0;																										// アニメカウントをリセット
		_seDamage->Play();																									// 死亡音
		int effectMot;																										// エフェクトのモーションID
		// 死亡エフェクトを出す
		if(_arrow >= 0)																										// 右向きなら
		{
			effectMot = PT_EFFECT_R_BOMB;																					// 右向きの爆発エフェクト
		}
		else																												// 左向きなら
		{
			effectMot = PT_EFFECT_L_BOMB;																					// 左向きの爆発エフェクト
		}
		_scenegamemain->AddEnemyDeathEffect(VGet(_pos.x, _pos.y, 0.0f), _arrow, effectMot);									// エネミー死亡エフェクト追加
	}
	// 死亡カウントを進める
	if(_isdeath && _deathcnt > 0)																							// 死亡中かつカウントが0より大きいなら
	{
		_deathcnt--;																										// カウントダウン
	}
	// 復活タイミング: カウントが0になったら復活させる
	if(_isdeath && _deathcnt == 0)																							// 死亡中かつカウントが0になったら
	{
		_isdeath = false;																									// 復活する
		_hp = _maxhp;																										// HPを回復
		_use = true; 																										// 使用する
		_motcnt = 0;																										// モーションカウントをリセット
		_animcnt = 0;																										// アニメカウントをリセット
		// 復活時のモーションをセット
		if(_arrow > 0)																										// 右向きなら
		{
			ChangeMotion(PT_ENEMY1_R_RUN);																					// 右向きの移動モーションにする
		}
		else																												// 左向きなら
		{
			ChangeMotion(PT_ENEMY1_L_RUN);																					// 左向きの移動モーションにする
		}

	}

	// 死亡中は何もしない
	if(_isdeath)																											// 死亡中なら
	{
		return;																												// 処理終了
	}

	int motChg = -1; // モーション
	// 現在のモーションによって次のモーションを決める
	switch(_motId)																											// モーションIDによって分岐
	{
		case PT_ENEMY1_R_RUN:																								// 右歩きモーション
		case PT_ENEMY1_L_RUN:																								// 左歩きモーション
		{
			motChg = -1;																									// 変更なし
			break;
		}
		case PT_ENEMY1_R_ATTACK:																							// 右攻撃モーション
		case PT_ENEMY1_L_ATTACK:																							// 左攻撃モーション
		{
			motChg = -1;																									// 変更なし
			break;
		}
	}

	// モーションは変更されないか？
	if(motChg == -1 || motChg == _motId)																					// モーションが変更されないなら
	{
		_animcnt++;																											// アニメーションカウントを進める
		// モーションの今のフレームは終了したか？
		if(tblMotion[_motId].item[_motcnt].frameCnt <= _animcnt)															// フレームカウントを超えたら
		{
			_motcnt++;																										// モーションカウントを進める
			_animcnt = 0;																									// アニメーションカウントをリセット

			int loop = 1;																									// ループ用
			// コマンド処理ループ
			while(loop == 1)																								// コマンド処理ループ
			{
				// コマンド分岐
				switch(tblMotion[_motId].item[_motcnt].frameId)																// コマンドIDで分岐
				{
					case CHARA_MOTION_CMD_LOOP:																				// モーションループ
					{
						int motionIndex = tblMotion[_motId].item[_motcnt].frameCnt;											// ループ先のモーション
						_motcnt = motionIndex;																				// モーションカウントを変更
						break;
					}
					case CHARA_MOTION_CMD_MOTION:																			// モーション変更
					{
						int motionId = tblMotion[_motId].item[_motcnt].frameCnt;											// モーションのフレームカウント
						ChangeMotion(motionId);																				// モーション変更
						loop = 0;																							// ループ終了
						break;
					}
					case CHARA_MOTION_CMD_SE:																				// SE再生
					{
						// 死亡中でなく使用中ならSEを再生
						if(!_isdeath && _use)																				// 死亡中でなく使用中なら
						{
							int seId = tblMotion[_motId].item[_motcnt].frameCnt;											// エネミーのフレームカウント
							// SE
							switch (seId)
							{
								case ENEMY_SE_ATTACK:																		// エネミー攻撃SE
								{
									_seAttack->Play();																		// 攻撃音再生
									break;
								}
							}
						}
						_motcnt++;																							// モーションカウントを進める
						break;
					}
					case CHARA_MOTION_CMD_ENEMYSLASHEFFECT:																	// エネミースラッシュエフェクト
					{
						int chrId = tblMotion[_motId].item[_motcnt].frameCnt;												// エフェクトのフレームカウント
						int sub_x = tblMotion[_motId].item[_motcnt].mx;														// エフェクトのX座標
						int sub_y = tblMotion[_motId].item[_motcnt].my;														// エフェクトのY座標
						// 死亡中でなく使用中ならエフェクトを出す
						if(!_isdeath && _use)																				// 死亡中でなく使用中なら
						{
							_scenegamemain->AddEnemySlashEffect(
								VGet(static_cast<float>(_pos.x + sub_x), static_cast<float>(_pos.y + sub_y), 0.0f),			// エフェクトとエネミーの位置
								_arrow,																						// エフェクトの向き
								chrId																						// エフェクトのモーションID
							);
						}
						_motcnt++;																							// モーションカウントを進める
						break;
					}
					default:																								//デフォルト
					{
						loop = 0;																							// ループ終了
					}
				}
			}
		}
	}

	// モーションは変更されるか？
	if(motChg != -1 && motChg != _motId)																					// モーションが変更されるなら
	{
		ChangeMotion(motChg);																								// モーション変更
	}
}

//描画処理
void Enemy1NoMove::Draw(MATRIX mView)
{
	// 使用中でなく、かつ死亡中でもないなら描画しない
	if(!_use && !_isdeath)																							// 使用中でなく、かつ死亡中でもないなら
	{																												
		return;																										// 処理終了
	}																												
																													
	int x, y;																										
	int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);												// フレームIDを取得
	int cgId = tblFrame[frameId].cgId;																				// 画像IDを取得
																													
	VECTOR center = VGet(0.0f, 0.0f, 0.0f);																			// 中心座標
																													
	// 死亡中なら点滅処理																							
	if(_isdeath)																									// 死亡中なら
	{																												
		// 点滅処理																									
		if(_deathcnt > _blink_threshold)																			// 死亡カウントが60より大きいなら
		{																											
			_visible = false;																						// 画像を表示しない
		}																											
		else if(_deathcnt > 0)																						// 60以下なら
		{																											
			_visible = ((_deathcnt / _blink_interval) % 2) == 0;													// 点滅処理
		}																											
		else																										// 0になったら表示する
		{																											
			_visible = true;																						// 表示する
		}																											
	}																												
																													
	// 描画するか？																						   
	if(!_visible)																									// 描画しないなら
	{																												
		return;																										// 処理終了
	}																												
																													
	// 左右反転をして描画																							
	if(tblMotion[_motId].mirror_lr == 0)																			// 右向きの場合
	{																												
		x = static_cast<int>(_pos.x - tblFrame[frameId].cx);														// X座標
		y = static_cast<int>(_pos.y - tblFrame[frameId].cy);														// Y座標
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);									// ワールド座標
		world.x += tblFrame[frameId].w / 2;																			// 中心座標を計算
		world.y += tblFrame[frameId].h / 2;																			// 中心座標を計算
		MyDrawModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgEnemy[cgId]);			// 描画
		center = world;																								// 中心座標を保存
	}
	else
	{
		x = static_cast<int>(_pos.x) - (tblFrame[frameId].w - tblFrame[frameId].cx);								// X座標
		y = static_cast<int>(_pos.y) - tblFrame[frameId].cy;														// Y座標
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);									// ワールド座標
		world.x += tblFrame[frameId].w / 2;																			// 中心座標を計算
		world.y += tblFrame[frameId].h / 2;																			// 中心座標を計算
		MyDrawTurnModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgEnemy[cgId]);		// 描画
		center = world;																								// 中心座標を保存
	}

	// カーソルが乗っているならロックオン表示
	if(GetisCursor())																								// カーソルが乗っているなら
	{
		MyDrawCenterGraph(mView, center, _cgLockOn);																// ロックオン表示
	}
}