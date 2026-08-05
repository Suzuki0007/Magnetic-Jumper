#include "sitemeffect.h"
#include "mydraw.h"
#include "framedata.h"
#include "motiondata.h"


// コンストラクタ
SitemEffect::SitemEffect() : Effect()
{
	_pos = VGet(0, 0, 0);																				// 座標
	_rect = { 0, 0, 128, 128 };																			// 当たり判定矩形
	_use = false;																						// 使用中かどうか
	_motId = PT_EFFECT_ALL_SITEM;																		// モーションID
	_animcnt = 0;																						// アニメーションカウント
	_motcnt = 0;																						// モーションカウント
	LoadDivGraph("res/effect/EF_Sitemget.png", 39, 39, 1, 128, 128, &_cgEffect[PT_EFFECT_SITEM]);		// スコアアイテムエフェクト
}

// デストラクタ
SitemEffect::~SitemEffect()
{
	//何もしない
}

// 計算
void SitemEffect::Process()
{
	int motChg = -1;
	// モーション変更の有無を確認
	switch(_motId)													// 現在のモーションID
	{
		case PT_EFFECT_ALL_SITEM:
		{
			motChg = -1;											// 変更なし
			break;
		}
	}

	// モーションは変更されないか？
	if(motChg == -1 || motChg == _motId)							// 変更されなかったら
	{
		_animcnt++;													// アニメーションカウントを進める
		// モーションのフレーム数を超えたか？
		if(tblMotion[_motId].item[_motcnt].frameCnt <= _animcnt)	// フレーム数を超えた
		{
			_motcnt++;												// モーションカウントを進める
			_animcnt = 0;											// アニメーションカウントをリセット
			int loop = 1;											// ループ用変数
			while(loop == 1)										// ループ
			{
				switch(tblMotion[_motId].item[_motcnt].frameId)	// フレームIDを確認
				{
					case CHARA_MOTION_CMD_DELETE:					// キャラの使用を終了
					{
						_use = false;								// 使用しない
						loop = 0;									// ループ終了
						break;
					}
					default:										//デフォルト
					{
						loop = 0;									// ループ終了
						break;
					}
				}
			}
		}
	}

	// モーションは変更されるか？
	if(motChg != -1 && motChg != _motId)							// 変更されるなら
	{
		// 今と別のモーションに変更
		ChangeMotion(motChg);										// モーション変更
	}

}

// 描画
void SitemEffect::Draw(MATRIX mView)
{
	// 使用中でなければ描画しない
	if(!_use)																										// 使用中でなければ
	{
		return;																										// 描画しない
	}

	int x, y;
	int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);												// フレームIDを取得
	int cgId = tblFrame[frameId].cgId;																				// 画像IDを取得
	// 左右反転するか？
	if(tblMotion[_motId].mirror_lr == 0)																			// しないなら
	{
		// しない
		x = static_cast<int>(_pos.x - tblFrame[frameId].cx);														// X座標
		y = static_cast<int>(_pos.y - tblFrame[frameId].cy);														// Y座標
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);									// ワールド座標
		world.x += tblFrame[frameId].w / 2;																			// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算
		world.y += tblFrame[frameId].h / 2;																			// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算
		MyDrawModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgEffect[cgId]);			// 描画
	}
}
