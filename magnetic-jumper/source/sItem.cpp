#include "sitem.h"
#include "mydraw.h"
#include "gamepad.h"

Sitem::Sitem()
{
	_pos = VGet(0, 0, 0);	// 配置座標
	_rect = { 0, 0, 96, 96 }; // 当たり判定矩形
	LoadDivGraph("res/gimmick/Sitem.png", kAnimFrames, kAnimFrames, 1, 96, 96, _cgSitem);
	_animFrame = 0;
	_animWait = 4;  // 5フレで1コマ進む（= 12fps）。好みで調整
	_animCnt = 0;
	_hp = 1;				// 体力
	_debugViewCollision = 0;			// 体力
}

Sitem::~Sitem()
{
	for (int i = 0; i < kAnimFrames; ++i)
	{
		if(_cgSitem[i] != -1) { DeleteGraph(_cgSitem[i]); _cgSitem[i] = -1; }
	}
}

void Sitem::Input()
{
	if(gPad._trg & PAD_INPUT_4)
	{	// [a]キーでコリジョン表示切替
		_debugViewCollision = 1 - _debugViewCollision;	// 0と1を入れ替える
	}
}

void Sitem::Process()
{
	// 何もしない
	if(++_animCnt >= _animWait)
	{
		_animCnt = 0;
		_animFrame = (_animFrame + 1) % kAnimFrames;
	}
}

void Sitem::Draw(MATRIX mView)
{
	if(_hp <= 0)
	{
		return; // 体力が0以下なら描画しない
	}
	const int handle = _cgSitem[_animFrame];
	if(handle == -1) return;
	int x, y;
	x = static_cast<int>(_pos.x);
	y = static_cast<int>(_pos.y);
	VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);
	world.x += 32;
	world.y += 32;
	MyDrawTurnModiGraph(mView, world, 1.f, 0.f, _rect.w, _rect.h, handle);


	if(_debugViewCollision != 0)
	{
		// エネミーの当たり判定描画
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
		{
			// エネミーの当たり判定矩形（例: GetHitRectFromEnemy()があれば使う。なければ直接計算）
			MYRECT rc;
			rc.x = static_cast<int>(_pos.x + _rect.x);
			rc.y = static_cast<int>(_pos.y + _rect.y);
			rc.w = _rect.w;
			rc.h = _rect.h;
			MyDrawBox(mView, rc.x, rc.y, rc.x + rc.w, rc.y + rc.h, GetColor(0, 255, 0), TRUE);
		}
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}

}