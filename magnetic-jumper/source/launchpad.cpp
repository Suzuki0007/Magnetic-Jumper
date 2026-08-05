#include "launchpad.h"
#include "mydraw.h"
#include "gamemain.h"

// コンストラクタ
LaunchPad::LaunchPad() : CharaBase()
{
	_pos = VGet(0, 0, 0);																						// 座標
	_rect = { 48, 48, 96, 96 };																					// 当たり判定矩形
	_arrow = 0;																									// 向き
	_gravity = 0;																								// 重力による加速値
	_playingShot = false;																						// 発動アニメ再生中フラグ
	_frameIndex = 0;																							// アニメのコマ番号
	_tick = 0;																									// 経過フレーム
	_frameTicks = 10;																							// 1コマあたりのフレーム数
	_drawW = 96;
	_drawH = 192;
	_seTrigger = nullptr;																						// 発動SE

	// 発射台画像の読み込み
	LoadDivGraph("res/launchpad/LaunchPad.png", 1, 1, 1, 96, 96, &_cgLaunchPad[UP_LAUNCH_PAD]);					// 上向き発射台
	LoadDivGraph("res/launchpad/LaunchPad_Down.png", 1, 1, 1, 96, 96, &_cgLaunchPad[DOWN_LAUNCH_PAD]);			// 下向き発射台
	LoadDivGraph("res/launchpad/LaunchPad_L.png", 1, 1, 1, 96, 96, &_cgLaunchPad[LEFT_LAUNCH_PAD]);				// 左向き発射台
	LoadDivGraph("res/launchpad/LaunchPad_R.png", 1, 1, 1, 96, 96, &_cgLaunchPad[RIGHT_LAUNCH_PAD]);			// 右向き発射台

	_debugViewCollision = 0;	// デバッグ用の当たり判定表示はオフ

	_hIdle[0] = LoadGraph("res/Launchpad/Lpad1-2.png");															// 上向き発射台の待機アニメ
	_hIdle[1] = LoadGraph("res/Launchpad/Lpad2-2.png");															// 2コマ目
	_hIdle[2] = LoadGraph("res/Launchpad/Lpad3-2.png");															// 3コマ目

	_hShot[0] = LoadGraph("res/Launchpad/LPadS1.png");															// 上向き発射台の発動アニメ
	_hShot[1] = LoadGraph("res/Launchpad/LPadS2.png");															// 2コマ目
	_hShot[2] = LoadGraph("res/Launchpad/LPadS3.png");															// 3コマ目

	// 画像のサイズを取得
	if(_hIdle[0] != -1)																						// 画像が読み込まれている場合のみ
	{
		GetGraphSize(_hIdle[0], &_drawW, &_drawH);																// 画像のサイズを取得
		_seTrigger = new SoundItemSE("res/se/LpadSE.mp3", "SE_LAUNCHPAD");										// 発動SEの読み込み
		_seTrigger->SetVolume(80);																				// 音量を設定
	}
}

// デストラクタ
LaunchPad::~LaunchPad()
{
	// 発動SEの解放
	if(_seTrigger)								// 発動SEが存在する場合
	{
		_seTrigger->Stop();						// 再生停止
		_seTrigger = nullptr;					// ポインタをnullptrに設定
	}

	// 発射台画像の解放
	for(int i = 0; i < CG_LAUNCH_PAD; i++)
	{
		// 画像の解放
		if(_cgLaunchPad[i] != -1)				// 画像が読み込まれている場合のみ
		{
			DeleteGraph(_cgLaunchPad[i]);		// 画像の解放
		}
	}

	// 待機・発動画像の解放
	for(int i = 0; i < 3; ++i) 
	{
		// 画像の解放
		if(_hIdle[i] != -1)					// 画像が読み込まれている場合のみ
		{
			DeleteGraph(_hIdle[i]);				// 画像の解放
		}
		// 画像の解放
		if(_hShot[i] != -1)					// 画像が読み込まれている場合のみ
		{
			DeleteGraph(_hShot[i]);				// 画像の解放
		}
	}
}

// 入力
void LaunchPad::Input()
{
	// 開発用
	if(gPad._trg & PAD_INPUT_4)
	{	// [a]キーでコリジョン表示切替
		_debugViewCollision = 1 - _debugViewCollision;	// 0と1を入れ替える
	}
}

// 計算処理
void LaunchPad::Process()
{
	// フレーム進行
	if(++_tick >= _frameTicks)				// 1コマ分のフレームが経過 
	{
		_tick = 0;							// フレームカウンタをリセット
		++_frameIndex;						// コマ番号を進める

		// コマ番号の範囲チェック
		if(_playingShot)					// 発動アニメ再生中
		{
			// 発動アニメは 0..4 で終了
			if(_frameIndex >= 5)			// アニメ終了
			{
				_playingShot = false;		// 発動アニメ再生中フラグをオフ
				_frameIndex = 0;			// コマ番号をリセット
			}
		}
		else 
		{
			// 平常時は 0..4 ループ
			if(_frameIndex >= 5)			// コマ番号が範囲外
			{
				_frameIndex = 0;			// コマ番号をリセット
			}
		}
	}
}

// 描画
void LaunchPad::Draw(MATRIX mView)
{	
	int x, y;
	// 向きに応じた描画
	switch(_arrow)
	{
		case UP_LAUNCH_PAD:																		// 上向き発射台
		{
			int idx3 = _seq[_frameIndex];														// 0/1/2/1/0
			int handle;
			// 発動アニメ再生中かどうかで、描画する画像を切り替え
			if(_playingShot)																	// 発動アニメ再生中
			{
				handle = _hShot[idx3];															// 発動画像
			}
			else
			{
				handle = _hIdle[idx3];															// 待機画像
			}
			x = static_cast<int>(_pos.x);														// X座標
			y = static_cast<int>(_pos.y);														// Y座標
			VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);			// ワールド座標
			world.x += 32;																		// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算
			world.y += 32;																		// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算
			MyDrawModiGraph(mView, world, 1.f, 0.f, 96, 192, handle);							// 上向き発射台の描画
			break;
		}
		case DOWN_LAUNCH_PAD:																	// 下向き発射台
		{
			x = static_cast<int>(_pos.x);														// X座標
			y = static_cast<int>(_pos.y);														// Y座標
			VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);			// ワールド座標
			world.x += 32;																		// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算
			world.y += 32;																		// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算
			MyDrawModiGraph(mView, world, 1.f, 0.f, 96, 96, _cgLaunchPad[DOWN_LAUNCH_PAD]);		// 下向き発射台の描画
			break;
		}
		case LEFT_LAUNCH_PAD:																	// 左向き発射台
		{
			x = static_cast<int>(_pos.x);														// X座標
			y = static_cast<int>(_pos.y);														// Y座標
			VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);			// ワールド座標
			world.x += 32;																		// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算
			world.y += 32;																		// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算
			MyDrawModiGraph(mView, world, 1.f, 0.f, 96, 96, _cgLaunchPad[LEFT_LAUNCH_PAD]);		// 左向き発射台の描画
			break;
		}
		case RIGHT_LAUNCH_PAD:																	// 右向き発射台
		{
			x = static_cast<int>(_pos.x);														// X座標
			y = static_cast<int>(_pos.y);														// Y座標
			VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);			// ワールド座標
			world.x += 32;																		// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算
			world.y += 32;																		// 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算
			MyDrawModiGraph(mView, world, 1.f, 0.f, 96, 96, _cgLaunchPad[RIGHT_LAUNCH_PAD]);	// 右向き発射台の描画
			break;
		}
		// --- デバッグ用当たり判定描画 ---
		if(_debugViewCollision != 0)
		{
			// ギミックの当たり判定矩形
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
			{
				MYRECT rc;
				rc.x = static_cast<int>(_pos.x);
				rc.y = static_cast<int>(_pos.y);
				rc.w = _rect.w;
				rc.h = _rect.h;
				MyDrawBox(mView, rc.x, rc.y, rc.x + rc.w, rc.y + rc.h, GetColor(0, 255, 0), TRUE);
			}
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		}

	}
}

// 発動	
void LaunchPad::OnTriggered()
{
	// すでに発動アニメ再生中なら無視
	if(_playingShot)			// すでに発動アニメ再生中
	{ 
		return;					// 無視
	}
	_playingShot = true;		// 発動アニメ再生中フラグをオン
	_frameIndex = 0;			// コマ番号をリセット
	_tick = 0;					// フレームカウンタをリセット
	// 発動SEの再生
	if(_seTrigger)				// 発動SEが存在する場合
	{
		_seTrigger->Stop();		// 念のため停止してから再生
		_seTrigger->Play();		// 発動SEの再生
	}
}