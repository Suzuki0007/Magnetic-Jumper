#include "gimmic.h"
#include "motiondata.h"
#include "framedata.h"
#include "mydraw.h"
#include "gamemain.h"
#include "scenegamemain.h" // ★ 追加：SceneGameMainの完全な型定義を取得

//コンストラクタ
Gimmic::Gimmic(SceneGameMain* scenegamemain) : CharaBase(), _sceneGameMain(scenegamemain)
{
	_pos = VGet(0, 0, 0);
	_rect = { -96, -70, 192, 60 };
	_arrow = 1;
	_motId = PT_GIMMICK_FLOOR;
	_animcnt = 0;
	_motcnt = 0;
	_useGravity = 0;
	_gravity = 0;
	_speed = 0;

	_debugViewCollision = 0;	// デバッグ用の当たり判定表示はオフ

	for (int i = 0; i < _PT_GIMMICK_ALLNUM_; i++)
	{
		_cgGimmick[i] = -1;
	}

	LoadDivGraph("res/gimmick/Movefloor.png", 1, 1, 1, 192, 60, &_cgGimmick[PT_GIMMICK_FLOOR_]);

	// --- 追加: 上下移動初期化 ---
	_arrowY = 1;
	_speedY = 1; // ゆっくり移動
	_baseY = _pos.y;
	//_maxY = 60; // 上下移動範囲

	_minX = 0;
	_maxX = 0;
	_minY = 0;
	_maxY = 0;
}

//デストラクタ
Gimmic::~Gimmic()
{
	for( int i = 0; i < _PT_GIMMICK_ALLNUM_; i++ )
	{
		if( _cgGimmick[i] != -1 )
		{
			DeleteGraph( _cgGimmick[i] );
		}
	}
}



//入力
void Gimmic::Input()
{
	// 開発用
	if (gPad._trg & PAD_INPUT_4)
	{	// [a]キーでコリジョン表示切替
		_debugViewCollision = 1 - _debugViewCollision;	// 0と1を入れ替える
	}
	// 基底クラスでは何もしない
}

void Gimmic::SetMoveRange(float minX, float maxX, float minY, float maxY)
{
	_minX = minX;
	_maxX = maxX;
	_minY = minY;
	_maxY = maxY;
}

//計算
void Gimmic::Process()
{
    // 移動量初期化
    _moveX = 0;
    _moveY = 0;

    // 横移動
    int prevX = static_cast<int>(_pos.x);
    int prevY = static_cast<int>(_pos.y);
    int motChg = -1; // -1ならモーション変更なし
    switch (_motId)
    {
    case PT_GIMMICK_FLOOR:
    {
        int mx = 0;
        int speed = 2; // 移動速度
        mx = _arrow * speed;
        _pos.x += static_cast<float>(mx);
        if (_sceneGameMain->CheckPlayerMove(mx, 0) == 0)
        {
            _arrow *= -1;// 方向転換
        }
        break;
    }
    }
    int newX = static_cast<int>(_pos.x);
    _moveX = newX - prevX;

    // 上下移動（必要なら）
    // ここに上下移動処理を追加する場合は、_moveYも同様に計算
    int newY = static_cast<int>(_pos.y);
    _moveY = newY - prevY;

    // モーションは変更されないか？
	if (motChg == -1 || motChg == _motId)
	{
		// モーション分移動
		// mx,myに移動値を得る
		int mx, my;
		mx = tblMotion[_motId].item[_motcnt].mx;
		my = tblMotion[_motId].item[_motcnt].my;
		// 移動してみる
		_pos.x += static_cast<float>(mx);
		_pos.y += static_cast<float>(my);

		_animcnt++;
		// モーションの今のフレームは終了したか？
		if (tblMotion[_motId].item[_motcnt].frameCnt <= _animcnt)
		{
			// 次のフレームへ
			_motcnt++;
			_animcnt = 0;
			// 次のフレームはコマンドか？
			// コマンドが複数連続で処理できるように、ループをさせておく
			int loop = 1;
			while (loop == 1)
			{
				// コマンド分岐
				switch (tblMotion[_motId].item[_motcnt].frameId)
				{
				case CHARA_MOTION_CMD_LOOP:
				{	// モーションをループする(frameCntにモーションindex指定)
					int motionIndex = tblMotion[_motId].item[_motcnt].frameCnt;
					_motcnt = motionIndex;
					break;
				}

				case CHARA_MOTION_CMD_MOTION:
				{	// モーションを変更する(frameCntにモーションID指定)
					int motionId = tblMotion[_motId].item[_motcnt].frameCnt;
					motChg = motionId;
					loop = 0; // ループ終了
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
	if (motChg != -1 && motChg != _motId)
	{
		// 今と別のモーションに変更
		ChangeMotion(motChg);
	}
}

//描画
void Gimmic::Draw(MATRIX mView)
{
	int x, y;
	int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);
	int cgId = tblFrame[frameId].cgId;
	if (tblMotion[_motId].mirror_lr == 0)
	{
		x = static_cast<int>(_pos.x - tblFrame[frameId].cx);
		y = static_cast<int>(_pos.y - tblFrame[frameId].cy);
		VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);
		world.x += tblFrame[frameId].w / 2;
		world.y += tblFrame[frameId].h / 2;
		MyDrawModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgGimmick[cgId]);
	}
	//else
	//{
	//	x = static_cast<int>(_pos.x) - (tblFrame[frameId].w - tblFrame[frameId].cx);
	//	y = static_cast<int>(_pos.y) - tblFrame[frameId].cy;
	//	VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);
	//	world.x += tblFrame[frameId].w / 2;
	//	world.y += tblFrame[frameId].h / 2;
	//	MyDrawTurnModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgGimmick[cgId]);
	//}

	// --- デバッグ用当たり判定描画 ---
	if (_debugViewCollision != 0)
	{
		// ギミックの当たり判定矩形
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

		// モーション側の当たり判定描画
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
		{
			int tblColor[] =
			{
				0,
				static_cast<int>(GetColor(255,0,0)),
				static_cast<int>(GetColor(0,0,255)),
				static_cast<int>(GetColor(255,0,255)),
			};
			int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);
			for (int ii = 0; ii < CHARA_HITRECT_NUM; ii++)
			{
				int type = tblFrame[frameId].hit[ii].type;
				if (type != PLAYER_HITRECT_TYPE_NONE)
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

	// --- 追加: ギミック座標デバッグ表示 ---
	DrawFormatString(400, 300, GetColor(255,255,0), "Gimmic X: %.1f Y: %.1f", _pos.x, _pos.y);
}