#include "bullet.h"
#include "motiondata.h"
#include "framedata.h"
#include "mydraw.h"
#include "gamemain.h"
#include <cmath>

// コンストラクタ
Bullet::Bullet()
{
	_pos = VGet(0, 0, 0);																		// 座標
	_rect = { -64, -40, 128, 80 };																// 当たり判定矩形
	_motId = PT_EFFECT_R_SHOT;																	// モーション
	_animcnt = 0;																				// アニメーションカウント
	_motcnt = 0;																				// モーションカウント
	_arrow = 0;																					// 向き
	_speed = static_cast<int>(8.0f);															// 移動速度
	_use = false;																				// 使用中かどうか
	_dirX = 0.0f;																				// X方向ベクトル
	_dirY = 0.0f;																				// Y方向ベクトル
	_useDirection = false;																		// 方向ベクトルを使用するかどうか
	LoadDivGraph("res/Effect/En2_shotpng.png", 6, 6, 1, 128, 80, &_cgBullet[PT_EFFECT_SHOT]);	// 弾画像の読み込み
}

// デストラクタ
Bullet::~Bullet()
{
	// 弾画像の解放
	for(int i = 0; i < _PT_EFFECT_ALLNUM_; i++)
	{
		// 弾画像が読み込まれていたら解放
		if(_cgBullet[i] != -1)				// 弾画像が存在するか？
		{
			DeleteGraph(_cgBullet[i]);		// 弾画像を削除
		}
	}
}

// 入力処理
void Bullet::Input()
{
	// 開発用
	if(gPad._trg & PAD_INPUT_4)
	{	// [a]キーでコリジョン表示切替
		_debugViewCollision = 1 - _debugViewCollision;	// 0と1を入れ替える
	}
}

// 当たり判定をフレームから取り出す
void Bullet::UpdateCollisionRect()
{
	int frameSymbol = tblMotion[_motId].item[_motcnt].frameId;		// 現在のフレームを取得
	int frameIdx = SearchFrame(frameSymbol);						// フレームデータを検索
	// フレームが見つからなかったら終了
	if(frameIdx < 0)												// フレームが見つからなかったら
	{
		return;														// 処理終了
	}

	int w = tblFrame[frameIdx].w;									// フレーム幅
	int h = tblFrame[frameIdx].h;									// フレーム高さ
	int cx = tblFrame[frameIdx].cx;									// フレームの中心X座標
	int cy = tblFrame[frameIdx].cy;									// フレームの中心Y座標

	_rect.x = -cx;													// 当たり判定矩形(X軸)をフレームにする
	_rect.y = -cy;													// 当たり判定矩形(Y軸)をフレームにする
	_rect.w = w;													// 当たり判定矩形(幅)をフレームにする
	_rect.h = h;													// 当たり判定矩形(高さ)をフレームにする
}

// 計算処理
void Bullet::Process()
{
	int motChg = -1;																	// モーション変更

	// 弾の移動処理
	switch(_motId)																		// 現在のモーションID
	{
		case PT_EFFECT_R_SHOT:
		case PT_EFFECT_L_SHOT:
		{
			// 弾が使用中だったら移動処理をする
			if(_use == true)															// 使用中の場合
			{
				// 弾が使用中の場合の処理
				if(_useDirection)														// 方向ベクトルを使用するか？
				{
					_pos.x += _speed * _dirX;											// 弾のX座標を移動
					_pos.y += _speed * _dirY;											// 弾のY座標を移動
				}
				else																	// 方向ベクトルを使用しない場合
				{
					// 従来の左右移動
					if(_arrow < 0)
					{
						// 左向きの弾
						_pos.x -= _speed;												// 弾のX座標を移動
						_motId = PT_EFFECT_L_SHOT;										// モーションを左向き弾に変更
					}
					else
					{
						// 右向きの弾
						_pos.x += _speed;												// 弾のX座標を移動
						_motId = PT_EFFECT_R_SHOT;										// モーションを右向き弾に変更
					}
				}
			}
			break;
		}
	}

	// モーションは変更されないか？
	if(motChg == -1 || motChg == _motId)												// モーションが変更されていなかったら
	{
		_animcnt++;																		// アニメーションカウントを増やす
		// アニメーションカウントがフレーム数を超えたか？
		if(_animcnt >= tblMotion[_motId].item[_motcnt].frameCnt)						// フレーム数を超えたら
		{
			_motcnt++;																	// モーションカウントを増やす
			_animcnt = 0;																// アニメーションカウントをリセット
			int loop = 1;																// ループ
			// ループ処理
			while(loop == 1)															// ループ中
			{
				// モーションコマンド判定
				switch(tblMotion[_motId].item[_motcnt].frameId)						// モーションコマンド判定
				{
					case CHARA_MOTION_CMD_LOOP:											// モーションループ
					{
						int motionIndex = tblMotion[_motId].item[_motcnt].frameCnt;		// ループ先のモーション
						_motcnt = motionIndex;											// モーションカウントをループ先に変更
						break;
					}
					default:															// デフォルト
					{
						loop = 0;														// ループ終了
					}
				}
			}
		}
	}

	// モーションは変更されるか？
	if(motChg != -1 && motChg != _motId)													// モーションが変更されたら
	{
		ChangeMotion(motChg);																// モーション変更
	}

	UpdateCollisionRect();																	// 当たり判定更新
}

// 描画
void Bullet::Draw(MATRIX mView)
{
	// 使用されていなければ描画しない
	if(!_use)																	// 使用されていなければ
	{
		return;																	// 描画しない
	}

	int frameIdx = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);		// フレームデータを検索
	// フレームが見つからなかったら終了
	if(frameIdx < 0)															// フレームが見つからなかったら
	{
		return;																	// 処理終了
	}

	int cgId = tblFrame[frameIdx].cgId;											// 画像のIDを取得
	int w = tblFrame[frameIdx].w;												// フレーム幅
	int h = tblFrame[frameIdx].h;												// フレーム高さ
	int cx = tblFrame[frameIdx].cx;												// フレームの中心X座標
	int cy = tblFrame[frameIdx].cy;												// フレームの中心Y座標

	VECTOR world = _pos;														// ワールド座標

	float angle = 0.0f;															// 角度初期化
	// 方向ベクトルから角度を計算
	if(std::fabs(_dirX) > 1e-6f || std::fabs(_dirY) > 1e-6f)					// 方向ベクトルがゼロでないなら
	{
		angle = std::atan2(_dirY, _dirX);										// 方向ベクトルから角度を計算
	}

	// ミラー判定
	if(tblMotion[_motId].mirror_lr == 0)										// ミラーなし
	{
		MyDrawModiGraph(mView, world, 1.f, angle, w, h, _cgBullet[cgId]);		// 描画
	}
	else																		// ミラーあり
	{
		MyDrawTurnModiGraph(mView, world, 1.f, angle, w, h, _cgBullet[cgId]);	// 描画
	}
}