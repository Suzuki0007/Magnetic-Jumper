#include "landingeffect.h"
#include "framedata.h"
#include "motiondata.h"
#include "mydraw.h"

// コンストラクタ
LandingEffect::LandingEffect()
{
	_pos = VGet(0, 0, 0);																			// 座標
	_use = false;																					// 使用中ならtrue, 使用していないならfalse
	_motcnt = 0;																					// モーションカウンタ
	_animcnt = 0;																					// アニメーションカウンタ
	_motId = PT_EFFECT_R_LANDING;																	// モーションID
	LoadDivGraph("res/Effect/EF_Jumpdown.png", 4, 4, 1, 128, 96, &_cgEffect[PT_EFFECT_LANDING]);	// 着地エフェクト画像の読み込み
}


// デストラクタ
LandingEffect::~LandingEffect()
{
	// 何もしない
}

// 処理
void LandingEffect::Process()
{
	int motChg = -1;														// モーション変更 -1なら変更なし

	// モーションID
	switch(_motId)
	{
		case PT_EFFECT_R_LANDING:											// 右向き着地エフェクト
		case PT_EFFECT_L_LANDING:											// 左向き着地エフェクト
		{
			// 向きが0未満なら左向き、0以上なら右向き
			if(_arrow < 0)
			{
				_motId = PT_EFFECT_L_LANDING;								// 左向き着地エフェクト
			}
			else
			{
				_motId = PT_EFFECT_R_LANDING;								// 右向き着地エフェクト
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
						_use = false;										// 使用しない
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

	// モーション変更があるか？
	if(motChg != -1 && motChg != _motId)
	{
		ChangeMotion(motChg);												// モーション変更
	}
}

// 描画
void LandingEffect::Draw(MATRIX mView)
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
	// 左右反転するか？
	if(tblMotion[_motId].mirror_lr == 0) 
	{
		// しない
		x = static_cast<int>(_pos.x - tblFrame[frameId].cx);														// X座標
		y = static_cast<int>(_pos.y - tblFrame[frameId].cy);														// Y座標
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);									// ワールド座標
		world.x += tblFrame[frameId].w / 2;																			//画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように補正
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