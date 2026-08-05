#include "effect.h"
#include "framedata.h"
#include "motiondata.h"

// コンストラクタ
Effect::Effect() : CharaBase()
{
	_pos = VGet(0, 0, 0);							// 座標
	_use = false;									// 使用中ならtrue, 使用していないならfalse
	_motId = -1;									// モーションID
	_motcnt = 0;									// モーションカウンタ
	_animcnt = 0;									// アニメーションカウンタ
	// エフェクト画像全ての初期化
	for (int i = 0; i < _PT_EFFECT_ALLNUM_; i++)
	{
		_cgEffect[i] = 0;							// エフェクト画像の初期化
	}
}

// デストラクタ
Effect::~Effect()
{
	// エフェクト画像全ての削除
	for (int i = 0; i < _PT_EFFECT_ALLNUM_; i++)
	{
		DeleteGraph(_cgEffect[i]);					// エフェクト画像の削除
	}
}

// 計算
void Effect::Process()
{
	// 何もしない
}

// 描画
void Effect::Draw(MATRIX mView)
{
	//何もしない
}

void Effect::SetEffect(VECTOR pos, int motId, int arrow, bool use)
{
	_pos = pos;				// 座標
	_arrow = arrow;			// 向き
	_motId = motId;			// モーションID
	_motcnt = 0;			// モーションカウンタ
	_animcnt = 0;			// アニメーションカウンタ
	_use = use;				// 使用中ならtrue, 使用していないならfalse
}

void Effect::SetNoArrowEffect(VECTOR pos, int motId, bool use)
{
	_pos = pos;				// 座標
	_motId = motId;			// モーションID
	_motcnt = 0;			// モーションカウンタ
	_animcnt = 0;			// アニメーションカウンタ
	_use = use;				// 使用中ならtrue, 使用していないならfalse
}

