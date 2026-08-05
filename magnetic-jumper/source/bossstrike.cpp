#include "bossstrike.h"
#include "framedata.h"
#include "motiondata.h"
#include "mydraw.h"

// コンストラクタ
BossStrike::BossStrike() : Effect()
{
	_pos = VGet(0, 0, 0);																						// 座標
	_use = false;																								// 使用中ならtrue, 使用していないならfalse
	_motId = PT_EFFECT_R_BOSSSTRIKE;																			// モーションID
	_motcnt = 0;																								// モーションカウンタ
	_animcnt = 0;																								// アニメーションカウンタ
	LoadDivGraph("res/Effect/EF_BossStrike.png", 13, 13, 1, 330, 180, &_cgEffect[PT_EFFECT_BOSSSTRIKE]);		// ボス攻撃エフェクト画像の読み込み
}

// デストラクタ
BossStrike::~BossStrike()
{
	// 何もしない
}

// 計算
void BossStrike::Process()
{
	int motChg = -1;														// モーション変更 -1なら変更なし
	// モーションID
	switch(_motId)
	{
		case PT_EFFECT_R_BOSSSTRIKE:										// 右向きボス攻撃エフェクト
		case PT_EFFECT_L_BOSSSTRIKE:										// 左向きボス攻撃エフェクト
		{
			// 向きが0未満なら左向き、0以上なら右向き
			if(_arrow < 0)
			{
				_motId = PT_EFFECT_L_BOSSSTRIKE;							// 左向きボス攻撃エフェクト
			}
			else
			{
				_motId = PT_EFFECT_R_BOSSSTRIKE;							// 右向きボス攻撃エフェクト
			}
			break;
		}
	}

	// モーションは変更されないか？
	if(motChg == -1 || motChg == _motId)
	{
		_animcnt++;															// アニメーションカウンタを進める
		// アニメーションカウンタがフレーム数を超えたか？
		if(tblMotion[_motId].item[_motcnt].frameCnt <= _animcnt)
		{
			_motcnt++;														// モーションカウンタを進める
			_animcnt = 0;													// アニメーションカウンタを0に戻す
			int loop = 1;													// ループ用
			// ループするか？
			while(loop == 1)
			{
				switch(tblMotion[_motId].item[_motcnt].frameId)				// どのモーションコマンドか？
				{
					case CHARA_MOTION_CMD_DELETE:							// エフェクト削除
					{
						_use = false;										//使用しない
						loop = 0;											// ループ終了
						break;
					}
					default:												// デフォルト
					{
						loop = 0;											// ループ終了
					}
				}
			}
		}
	}

	// モーションは変更されたか？
	if(motChg != -1 && motChg != _motId)
	{
		ChangeMotion(motChg);												// モーション変更
	}
}

// 描画
void BossStrike::Draw(MATRIX mView)
{
	// 使用中かどうか？
	if(!_use)
	{
		return;																										// 使用していないなら何もしない
	}

	int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);												// フレームIDを取得
	// フレームが見つからないか？
	if(frameId == -1)
	{
		return;																										// 見つからなければ何もしない
	}

	int cgId = tblFrame[frameId].cgId;																				// 画像IDを取得
	int x, y;
	// 画像を左右反転するか？
	if(tblMotion[_motId].mirror_lr == 1)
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
