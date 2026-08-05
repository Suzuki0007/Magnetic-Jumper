#include "lifeeffect.h"
#include "mydraw.h"
#include "framedata.h"
#include "motiondata.h"

// コンストラクタ
LifeEffect::LifeEffect() : Effect()
{
	_pos = VGet(0, 0, 0);																			// 座標
	_rect = { 0, 0, 64, 64 };																		// 当たり判定矩形
	_use = false;																					// 使用中かどうか
	_motId = PT_EFFECT_ALL_LIFE;																	// モーションID
	_animcnt = 0;																					// アニメーションカウント
	_motcnt = 0;																					// モーションカウント
	LoadDivGraph("res/effect/EF_HealGet.png", 39, 39, 1, 128, 128, &_cgEffect[PT_EFFECT_LIFE]);		// ライフエフェクト
}

// デストラクタ
LifeEffect::~LifeEffect()
{
	// 何もしない
}

// 計算
void LifeEffect::Process()
{
	int motChg = -1;
	// モーションの変更があるか？
	switch(_motId)														// 現在のモーションID
	{
		case PT_EFFECT_ALL_LIFE:
		{
			motChg = -1;												// 変更なし
			break;
		}
	}

	// モーションは変更されないか？
	if(motChg == -1 || motChg == _motId)								// 変更なしまたは同じモーションだったら
	{
		_animcnt++;														// アニメーションカウントを進める
		if(tblMotion[_motId].item[_motcnt].frameCnt <= _animcnt)		// アニメーションカウントが現在のモーションのフレーム数を超えたら
		{
			_motcnt++;													// モーションカウントを進める
			_animcnt = 0;												// アニメーションカウントをリセット
			int loop = 1;												// ループ用変数
			while(loop == 1)											// ループ
			{
				switch(tblMotion[_motId].item[_motcnt].frameId)		// 現在のモーションのフレームID
				{
					case CHARA_MOTION_CMD_DELETE:						// モーション終了
					{
						_use = false;									// 使用しない
						loop = 0;										// ループ終了
						break;
					}
					default:											// デフォルト
					{
						loop = 0;										// ループ終了
						break;
					}
				}
			}
		}
	}

	// モーションが変更されたか？
	if(motChg != -1 && motChg != _motId)								// 変更されたら
	{
		ChangeMotion(motChg);											// モーション変更
	}
}

// 描画
void LifeEffect::Draw(MATRIX mView)
{
	// 使用中でなければ何もしない
	if(!_use)																									// 使用中でなければ
	{
		return;																									// 何もしない
	}

	int x, y;
	int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);											// フレームIDを取得
	int cgId = tblFrame[frameId].cgId;																			// 画像IDを取得
	// 左右反転するか？
	if(tblMotion[_motId].mirror_lr == 0)																		// しなければ
	{
		// しない
		x = static_cast<int>(_pos.x - tblFrame[frameId].cx);													// X座標
		y = static_cast<int>(_pos.y - tblFrame[frameId].cy);													// Y座標
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);								// ワールド座標
		world.x += tblFrame[frameId].w / 2;																		// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算
		world.y += tblFrame[frameId].h / 2;																		// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算
		MyDrawModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgEffect[cgId]);		// 描画
	}

}