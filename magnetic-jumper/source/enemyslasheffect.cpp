#include "enemyslasheffect.h"
#include "framedata.h"
#include "motiondata.h"
#include "mydraw.h"

// コンストラクタ
EnemySlashEffect::EnemySlashEffect() : Effect()
{
	_pos = VGet(0, 0, 0);																			// 配置座標
	_use = false;																					// 使用中ならtrue, 使用していないならfalse
	_motId = PT_EFFECT_R_SLASH;																		// モーションID。初期は走るエフェクト
	_motcnt = 0;																					// モーションカウンタ。0から
	_animcnt = 0;																					// アニメーションカウンタ。0から

	LoadDivGraph("res/Effect/EF_SLASH.png", 12, 12, 1, 396, 216, &_cgEffect[PT_EFFECT_SLASH]);		// エネミーの斬撃エフェクト画像の読み込み
}

// デストラクタ
EnemySlashEffect::~EnemySlashEffect()
{
	// 何もしない
}

// 処理
void EnemySlashEffect::Process()
{
	if(!_use) return;												// 使用されていなければ何もしない

	int motChg = -1;												// モーション変更があるならそのID、ないなら-1

	// 向きによってモーションを変える
	switch(_motId)
	{
		case PT_EFFECT_R_SLASH:										// 右向き斬撃
		case PT_EFFECT_L_SLASH:										// 左向き斬撃
		{
			// 向きが0未満なら左向き、0以上なら右向き
			if(_arrow < 0)
			{
				_motId = PT_EFFECT_L_SLASH;							// 左向き
			}
			else
			{
				_motId = PT_EFFECT_R_SLASH;							// 右向き
			}
			break;
		}
	}

	// モーションは変更されないか？
	if(motChg == -1 || motChg == _motId)
	{
		_animcnt++;													// 1フレームずつ進める

		// 現在のモーションのフレーム数を超えたか？
		if(tblMotion[_motId].item[_motcnt].frameCnt <= _animcnt)
		{
			_motcnt++;												// モーションカウンタを進める
			_animcnt = 0;											// アニメーションカウンタをリセット

			int loop = 1;											// ループ用
			while(loop == 1)										// ループするか？
			{
				switch(tblMotion[_motId].item[_motcnt].frameId)	// どのモーションコマンドか？
				{
					case CHARA_MOTION_CMD_DELETE:					// エフェクト削除
					{
						_use = false;								//使用しない
						loop = 0;									// ループ終了
						break;
					}
					default:										//デフォルト
					{
						loop = 0;									// ループ終了
					}
				}
			}
		}
	}
	// モーションが変わるかどうか？
	if(motChg != -1 && motChg != _motId)
	{
		ChangeMotion(motChg);										// モーション変更
	}
}

// 描画
void EnemySlashEffect::Draw(MATRIX mView)
{
	//使用中かどうか？
	if(!_use)
	{
		return;																										// 使用されていなければ何もしない
	}

	int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);												// フレームIDを取得

	// フレームが見つからないかどうか？
	if(frameId == -1) 
	{
		return;																										// フレームが見つからないなら描画しない
	}

	int cgId = tblFrame[frameId].cgId;																				// 画像IDを取得
	int x, y;

	// 画像の向きによって描画方法を変えるかどうか？
	if(tblMotion[_motId].mirror_lr == 0)
	{
		// しない
		x = static_cast<int>(_pos.x - tblFrame[frameId].cx);														// X座標
		y = static_cast<int>(_pos.y - tblFrame[frameId].cy);														// Y座標
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);									// ワールド座標
		world.x += tblFrame[frameId].w / 2;																			// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように補正
		world.y += tblFrame[frameId].h / 2;																			// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように補正
		MyDrawModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgEffect[cgId]);			// 描画
	}
	else
	{
		// する
		x = static_cast<int>(_pos.x - (tblFrame[frameId].w - tblFrame[frameId].cx));								// X座標
		y = static_cast<int>(_pos.y - tblFrame[frameId].cy);														// Y座標
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);									// ワールド座標
		world.x += tblFrame[frameId].w / 2;																			// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように補正
		world.y += tblFrame[frameId].h / 2;																			// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように補正
		MyDrawTurnModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgEffect[cgId]);		// 描画
	}
}