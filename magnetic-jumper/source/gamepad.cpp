#include "DxLib.h"   
#include "winmain.h" 
#include "gamemain.h"
#include "GamePad.h" 
#include <cmath>     

GamePad::GamePad()
{
	_key = 0;  // ボタンの今の状態をゼロ（何も押されていない）にする
	_trg = 0;  // 「押された瞬間」の記録をゼロにする
	_rel = 0;  // 「離した瞬間」の記録をゼロにする
	// 複数のコントローラ用の初期化
	for(int i = 0; i < MUTIPAD_MAX; i++)
	{
		_m[i]._key = 0; // そのパッドの今のボタン状態をゼロにする
		_m[i]._trg = 0; // そのパッドの押された瞬間をゼロにする
		_m[i]._rel = 0; // そのパッドの離した瞬間をゼロにする
	}
}

GamePad::~GamePad()
{
	// 何もしない（特別なお掃除は不要）
}

namespace
{
	constexpr int DEAD_LEFT = 300;    // 左スティックの「無視するくらい小さい」範囲の大きさ
	constexpr int DEAD_RIGHT = 140;   // 右スティックの「無視するくらい小さい」範囲の大きさ
	constexpr float STICK_LPF = 0.35f; // スティックの値をなめらかにする割合（0～1）
}

void GamePad::Input()
{
	// ボタンの押し・離しを調べる準備
	int keyold = _key; // １フレーム前のボタン状態を覚えておく
	_key = GetJoypadInputState(DX_INPUT_KEY_PAD1); // 今のボタンの状態を取ってくる
	_trg = (_key ^ keyold) & _key; // 今押されていて、前は押されていなかったボタンを作る（押した瞬間）
	_rel = (_key ^ keyold) & ~_key; // 今は押されていなくて、前は押されていたボタン（離した瞬間）

	// たくさんのコントローラを扱うための番号表
	int padTbl[] =
	{
		DX_INPUT_KEY,	// 0: キーボード
		DX_INPUT_PAD1,	// 1: パッド1
		DX_INPUT_PAD2,	// 2: パッド2
		DX_INPUT_PAD3,	// 3: パッド3
		DX_INPUT_PAD4,	// 4: パッド4
		DX_INPUT_PAD5,	// 5: パッド5
		DX_INPUT_PAD6,	// 6: パッド6
		DX_INPUT_PAD7,	// 7: パッド7
		DX_INPUT_PAD8,	// 8: パッド8
		DX_INPUT_PAD9,	// 9: パッド9
		DX_INPUT_PAD10,	// 10: パッド10
		DX_INPUT_PAD11,	// 11: パッド11
		DX_INPUT_PAD12,	// 12: パッド12
		DX_INPUT_PAD13,	// 13: パッド13
		DX_INPUT_PAD14,	// 14: パッド14
		DX_INPUT_PAD15,	// 15: パッド15
		DX_INPUT_PAD16,	// 16: パッド16
	};
	for(int i = 0; i < MUTIPAD_MAX; i++)
	{
		int keyold = _m[i]._key;                          // そのパッドの前の状態を覚える
		_m[i]._key = GetJoypadInputState(padTbl[i]);      // そのパッドの今の状態を取ってくる
		_m[i]._trg = (_m[i]._key ^ keyold) & _m[i]._key;  // そのパッドで「今押した」ボタンを作る
		_m[i]._rel = (_m[i]._key ^ keyold) & ~_m[i]._key; // そのパッドで「今離した」ボタンを作る
	}

	DINPUT_JOYSTATE di{};                                  // コントローラの細かい値を入れる箱（全部ゼロで初期化）
	if(GetJoypadDirectInputState(DX_INPUT_PAD1, &di) == 0) // パッド1の生データが取れたら中を実行
	{
		auto filt = [](float prev, float now)
			{
				return prev * (1.0f - STICK_LPF) + now * STICK_LPF;
			};                                             // 前の値と今の値を混ぜて、急に変わらないようにする関数

		// 左スティックの処理
		float lx = (std::abs(di.X) > DEAD_LEFT) ? di.X / 1000.0f : 0.0f;    // 小さすぎたら0にする、そうでなければ1000で割る
		float ly = (std::abs(di.Y) > DEAD_LEFT) ? di.Y / 1000.0f : 0.0f;    // Yも同じ
		stickX = filt(stickX, lx);                                          // なめらかに更新する
		stickY = filt(stickY, ly);                                          // なめらかに更新する

		// 右スティックの処理 (Rx/Ry)
		float rx = (std::abs(di.Rx) > DEAD_RIGHT) ? di.Rx / 1000.0f : 0.0f; // 小さすぎたら0にする
		float ry = (std::abs(di.Ry) > DEAD_RIGHT) ? di.Ry / 1000.0f : 0.0f; // 小さすぎたら0にする
		if(std::abs(rx) < 0.01f && std::abs(ry) < 0.01f && std::abs(di.Rz) > DEAD_RIGHT)
		{
			rx = di.Rz / 1000.0f; // Rx, Ry がほとんど動いていないときは代わりに Rz を使う
		}

		// 小さい動きをちょっと大きく見せるための変換（曲線を使う）
		auto curve = [](float v) {
			float a = std::abs(v);     // 絶対値にする
			a = std::pow(a, 0.75f);    // 0.75乗して小さい値を少し強める
			return (v < 0 ? -a : a);   // もとの向き（プラスかマイナス）を戻す
			};
		rx = curve(rx);                // 右スティックXに変換を当てる
		ry = curve(ry);                // 右スティックYに変換を当てる

		stickRX = filt(stickRX, rx);   // なめらかに右スティックXを更新
		stickRY = filt(stickRY, ry);   // なめらかに右スティックYを更新
	}

}

