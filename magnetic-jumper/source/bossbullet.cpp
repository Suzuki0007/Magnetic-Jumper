#include "bossbullet.h"
#include "motiondata.h"
#include "framedata.h"
#include "mydraw.h"
#include "gamemain.h"
#include <cmath>

// コンストラクタ
BossBullet::BossBullet() : CharaBase()
{
	_pos = VGet(0, 0, 0); // 座標初期化
	_rect = { 5, 15, 115, 150 }; // 当たり判定矩形初期化
	_motId = PT_EFFECT_R_BOSSSHOT; // モーションID初期化
	_animcnt = 0; // アニメーションカウンタ初期化
	_motcnt = 0; // モーションカウンタ初期化
	_arrow = 0; // 向き初期化（右向き）
	_speed = static_cast<int>(8.0f); // 移動速度初期化
	_use = false; // 使用中なら1, 使用していないなら0
	_dirX = 0.0f; // 方向ベクトルX成分初期化
	_dirY = 0.0f; // 方向ベクトルY成分初期化
	_useDirection = false; // 方向ベクトルを使用しない
	LoadDivGraph("res/Effect/En2_shotpng.png", 6, 6, 1, 128, 80, &_cgBossBullet[PT_EFFECT_BOSSSHOT]);// 弾画像の読み込み
	// 追加: マーカー画像（既存のロックオン画像を流用）
	_cgMarker = LoadGraph("res/Lock_on2.png");
}

// デストラクタ
BossBullet::~BossBullet()
{
	for(int i = 0; i < _PT_EFFECT_ALLNUM_; i++)
	{
		if(_cgBossBullet[i] != -1)
		{
			DeleteGraph(_cgBossBullet[i]);
		}
	}
	if(_cgMarker != -1)
	{
		DeleteGraph(_cgMarker);
		_cgMarker = -1;
	}
}

// 入力
void BossBullet::Input()
{
	// 開発用
	if(gPad._trg & PAD_INPUT_4)
	{	// [a]キーでコリジョン表示切替
		_debugViewCollision = 1 - _debugViewCollision;	// 0と1を入れ替える
	}
	// 何もしない
}

// 計算
void BossBullet::Process()
{
	int motChg = -1;

	switch(_motId)
	{
	case PT_EFFECT_R_BOSSSHOT:
	case PT_EFFECT_L_BOSSSHOT:
		if(_use == true)
		{
			// 弾が使用中の場合の処理
			if(_useDirection)
			{
				// 方向ベクトルが設定されている場合はそちらを使用
				_pos.x += _speed * _dirX;
				_pos.y += _speed * _dirY;
			}
			else
			{
				// 従来の左右移動
				if(_arrow < 0)
				{
					// 左向きの弾
					_pos.x -= _speed;		// 弾のX座標を移動
					_motId = PT_EFFECT_L_BOSSSHOT;
				}
				else
				{
					// 右向きの弾
					_pos.x += _speed;		// 弾のX座標を移動
					_motId = PT_EFFECT_R_BOSSSHOT;
				}
			}
		}
		break;
	}

	// モーションは変更されないか？
	if(motChg == -1 || motChg == _motId)
	{
		_animcnt++;
		if(_animcnt >= tblMotion[_motId].item[_motcnt].frameCnt)
		{
			// 次のフレームへ
			_motcnt++;
			_animcnt = 0;
			int loop = 1;
			while(loop == 1)
			{
				switch(tblMotion[_motId].item[_motcnt].frameId)
				{
				case CHARA_MOTION_CMD_LOOP:
				{
					int motionIndex = tblMotion[_motId].item[_motcnt].frameCnt;
					_motcnt = motionIndex;
					break;
				}
				default:
				{	// コマンドじゃなかったのでループ終了
					loop = 0;
				}
				}
			}
		}
	}

	// モーションは変更されるか？
	if(motChg != -1 && motChg != _motId)
	{
		// 今と別のモーションに変更
		ChangeMotion(motChg);
	}
	// 描画中心に合わせたヒットボックスの原点補正（サイズは変更しない）
	{
		int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);
		int w = tblFrame[frameId].w;
		int h = tblFrame[frameId].h;
		int cx = tblFrame[frameId].cx;
		int cy = tblFrame[frameId].cy;
		int mirror = tblMotion[_motId].mirror_lr;

		// 描画中心 = _pos + (w/2 - cx, h/2 - cy) ただし左右反転時はXが反転
		// mirror==0: centerOffsetX = (w/2 - cx)
		// mirror!=0: centerOffsetX = (cx - w/2)
		float centerOffsetX = (mirror == 0) ? (w * 0.5f - cx) : (cx - w * 0.5f);
		float centerOffsetY = (h * 0.5f - cy);

		// _rect は左上オフセットなので、中心から半分引いた位置に置く
		_rect.x = static_cast<int>(centerOffsetX - _rect.w * 0.5f);
		_rect.y = static_cast<int>(centerOffsetY - _rect.h * 0.5f);
	}
}

// 描画
void BossBullet::Draw(MATRIX mView)
{
	if(!_use) return; // 使用されていなければ何もしない
	int x, y;
	int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);
	int cgId = tblFrame[frameId].cgId;
	if(tblMotion[_motId].mirror_lr == 0)
	{
		x = static_cast<int>(_pos.x - tblFrame[frameId].cx);
		y = static_cast<int>(_pos.y - tblFrame[frameId].cy);
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);
		world.x += tblFrame[frameId].w / 2;
		world.y += tblFrame[frameId].h / 2;
		// 方向ベクトルから角度（radian）を計算
		float dirX = _dirX;
		float dirY = _dirY;
		float angle = 0.0f;
		if(std::fabs(dirX) > 1e-6f || std::fabs(dirY) > 1e-6f)
		{
			angle = std::atan2(dirY, dirX); // 上向きで +pi/2 などの扱いはアートに合わせて調整
		}
		MyDrawModiGraph(mView, world, 1.f, angle, tblFrame[frameId].w, tblFrame[frameId].h, _cgBossBullet[cgId]);
	}
	else
	{
		x = static_cast<int>(_pos.x) - (tblFrame[frameId].w - tblFrame[frameId].cx);
		y = static_cast<int>(_pos.y) - tblFrame[frameId].cy;
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);
		world.x += tblFrame[frameId].w / 2;
		world.y += tblFrame[frameId].h / 2;
		// 方向ベクトルから角度（radian）を計算
		float dirX = _dirX;
		float dirY = _dirY;
		float angle = 0.0f;
		if(std::fabs(dirX) > 1e-6f || std::fabs(dirY) > 1e-6f)
		{
			angle = std::atan2(dirY, dirX); // 上向きで +pi/2 などの扱いはアートに合わせて調整
		}
		MyDrawTurnModiGraph(mView, world, 1.f, angle, tblFrame[frameId].w, tblFrame[frameId].h, _cgBossBullet[cgId]);
	}

	//  マーカー（弾が生きている間だけ表示）
	if(_hasTargetPos && _cgMarker != -1)
	{
		MyDrawCenterGraph(mView, _targetPos, _cgMarker);
	}

	// デバッグ表示: 当たり判定を表示する（_debugViewCollision が有効なとき）
	if(_debugViewCollision != 0)
	{
		// 弾の当たり判定矩形を描画
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
		{
			MYRECT rc;
			rc.x = static_cast<int>(_pos.x + _rect.x);
			rc.y = static_cast<int>(_pos.y + _rect.y);
			rc.w = _rect.w;
			rc.h = _rect.h;
			MyDrawBox(mView, rc.x, rc.y, rc.x + rc.w, rc.y + rc.h, GetColor(0, 255, 0), TRUE);
		}
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

		// モーション側の当たり判定（フレーム定義にあるヒット矩形）を描画
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
		{
			int tblColor[] =
			{
				0,
				static_cast<int>(GetColor(255,0,0)),
				static_cast<int>(GetColor(0,0,255)),
				static_cast<int>(GetColor(255,0,255)),
			};
			// frameId は上で計算済み
			for (int ii = 0; ii < CHARA_HITRECT_NUM; ii++)
			{
				int type = tblFrame[frameId].hit[ii].type;
				if(type != PLAYER_HITRECT_TYPE_NONE)
				{
					MYRECT rc = GetHitRectFromFrame(
						frameId,
						ii,
						static_cast<int>(_pos.x),
						static_cast<int>(_pos.y),
						tblMotion[_motId].mirror_lr
					);
					MyDrawBox(mView, rc.x, rc.y, rc.x + rc.w, rc.y + rc.h, tblColor[type], TRUE);
				}
			}
		}
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
}