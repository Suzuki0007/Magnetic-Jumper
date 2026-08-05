#include "dfloor.h"
#include "framedata.h"
#include "gamemain.h"
#include "motiondata.h"
#include "mydraw.h"

namespace {
	// タイミング定数（必要に応じて調整）
	constexpr int kFPS = 60;
	constexpr int kDisappearIntervalFrames = 3 * kFPS; // 3秒ごとに消える
	constexpr int kBlinkFrames = 30;                    // 再出現前の点滅フレーム数
	constexpr int kInvisibleFrames = 90;                // 完全に消えているフレーム数（例: 1秒）

	// 追加: 消える直前の発光フレーム数
	constexpr int kPreGlowFrames = 30;
	// 追加: 発光オーバーレイの描画スケール
	constexpr float kGlowScale = 1.12f;
}


Dfloor::Dfloor() : CharaBase()
{
	_pos = VGet(0, 0, 0);	// 配置座標
	_rect = { 0, 0, 91, 91 }; // 当たり判定矩形
	_cgDlfoor = LoadGraph("res/enegyball.png");
	_debugViewCollision = 0;

	// 追加: 初期状態は表示（ダメージ有効）
	_state = 0;        // Visible
	_stateFrame = 0;
	SetIsDamage(true);
}


Dfloor::~Dfloor()
{
	DeleteGraph(_cgDlfoor);
}



void Dfloor::Input()
{
	if(gPad._trg & PAD_INPUT_4)
	{	// [a]キーでコリジョン表示切替
		_debugViewCollision = 1 - _debugViewCollision;	       //デバッグ用当たり判定オンオフ
	}
}

void Dfloor::Process()
{
	// 表示→（3秒経過）→消える→（一定時間）→点滅10f→再出現
	switch (_state)
	{
	case 0: // Visible
		if(++_stateFrame >= kDisappearIntervalFrames) {
			_state = 1;           // Invisible へ
			_stateFrame = 0;
			SetIsDamage(false);   // 消えている間はダメージ無効
		}
		break;

	case 1: // Invisible（完全非表示）
		if(++_stateFrame >= (kInvisibleFrames - kBlinkFrames)) {
			_state = 2;           // Blink へ
			_stateFrame = 0;
			// 点滅中もダメージ無効のまま
		}
		break;

	case 2: // Blink（再出現前の点滅）
		if(++_stateFrame >= kBlinkFrames) {
			_state = 0;           // Visible へ
			_stateFrame = 0;
			SetIsDamage(true);    // 再出現でダメージ有効
		}
		break;
	}
	// 状態に応じて毎フレーム確実にダメージ判定の有効/無効を切替
	// Visible 以外（Invisible, Blink）はダメージ無効
	SetIsDamage(_state == 0);
}

void Dfloor::Draw(MATRIX mView)
{
	int x, y;
	x = static_cast<int>(_pos.x);
	y = static_cast<int>(_pos.y);
	VECTOR world = VGet(static_cast<float>(x + _rect.w / 2),
		static_cast<float>(y + _rect.h / 2),
		0.0f);
	//MyDrawModiGraph(mView, world, 1.f, 0.f, _rect.w, _rect.h,_cgDlfoor);

	// 点滅/非表示制御
	bool drawVisible = false;
	if(_state == 0) {
		drawVisible = true; // Visible
	}
	else if(_state == 2) {
		// Blink: 1フレームおきに表示
		drawVisible = ((_stateFrame % 2) == 0);
	} // _state == 1 のときは非表示

	if(drawVisible) {
	MyDrawModiGraph(mView, world, 1.f, 0.f, _rect.w, _rect.h,_cgDlfoor);

		// 追加: 消える直前の発光（Visible状態の終盤20f）
		if(_state == 0) {
			int remain = kDisappearIntervalFrames - _stateFrame; // 消失までの残フレーム
			if(remain > 0 && remain <= kPreGlowFrames) {
				// 残りが少ないほど強く発光（64→255へ線形）
				int step = (kPreGlowFrames - remain); // 0 .. kPreGlowFrames-1
				int alpha = 64 + (191 * step) / kPreGlowFrames; // 64..255
				SetDrawBlendMode(DX_BLENDMODE_ADD, alpha);
				MyDrawModiGraph(mView, world, kGlowScale, 0.f, _rect.w, _rect.h, _cgDlfoor);
				SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
			}
		}
	}

	if(_debugViewCollision != 0)
	{
		 // ダメージ無効中は当たり判定のデバッグ表示もしない
        if(drawVisible && _state == 0) {
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
		{
			MYRECT rc;
			rc.x = static_cast<int>(_pos.x + _rect.x);
			rc.y = static_cast<int>(_pos.y + _rect.y);
                rc.w = _rect.w+5;
                rc.h = _rect.h+5;
			MyDrawBox(mView, rc.x, rc.y, rc.x + rc.w, rc.y + rc.h, GetColor(0, 255, 0), TRUE);
		}
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        }
	}
}