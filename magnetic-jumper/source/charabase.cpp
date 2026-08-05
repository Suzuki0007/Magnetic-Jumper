#include "charabase.h"
#include "motiondata.h"
#include "framedata.h"
#include "gamemain.h"

//コンストラクタ
CharaBase::CharaBase()
{
	_pos = VGet(0, 0, 0);		// 座標
	_posPre = VGet(0, 0, 0);	// 前フレームの座標
	_rect = { 0, 0, 0, 0 };		// 当たり判定矩形
	_speed = 0;					// 移動速度
	_hp = 0;					// 現在の体力
	_maxhp = 0;					// 最大体力
	_arrow = 0;					// 向き
	_motId = -1;				// モーションID
	_motcnt = 0;				// モーションカウント
	_animcnt = 0;				// アニメーションカウント
	_useGravity = 1;			// 重力処理
	_gravity = 0;				// 重力加速値
	_stand = 0;					// 床に立っているかどうか
	_use = false;				// 使用中かどうか
	_debugViewCollision = 0;	// デバッグ用の当たり判定表示はオフ
	_dirX = 0.0f;				// X方向ベクトル
	_dirY = 0.0f;				// Y方向ベクトル
	_isMagnet = false;			// 引力攻撃をしたかどうか
	_useDirection = false;		// 方向ベクトルを使用するかどうか
	_isdamage = false;			// ダメージ受けてるか
	_isdeath = false;			// 死亡したかどうか
	_deathcnt = 0;				// 死亡時カウント
	_isdamagecnt = 0;			// ダメージ時カウント
	_arrowCnt = 0;				// 向き変更するのにかかる時のカウント
	_num = 0;					// 数数える用
	_seAttack = nullptr;		// 攻撃音
	_seDamage = nullptr;		// ダメージ音
	_seJump = nullptr;			// ジャンプ音
	_seLanding = nullptr;		// 着地音
	_seDash = nullptr;			// ダッシュ音
	_seWork = nullptr;			// 歩き音

	_jumpSEPlayed = false;		// ジャンプSEを再生したかどうか

	_isCursor = false;			// カーソルが有効かどうか
}

//デストラクタ
CharaBase::~CharaBase()
{
	// サウンドを削除
	// 攻撃音
	if(_seAttack)						// 攻撃音があれば
	{
		_seAttack->Stop();				// 停止
		gSndServer.Del(_seAttack);		// サウンドサーバーから削除
	}
	// ダメージ音
	if(_seDamage)						// ダメージ音があれば
	{
		_seDamage->Stop();				// 停止
		gSndServer.Del(_seDamage);		// サウンドサーバーから削除
	}
	// ジャンプ音
	if(_seJump)						// ジャンプ音があれば
	{
		_seJump->Stop();				// 停止
		gSndServer.Del(_seJump);		// サウンドサーバーから削除
	}
	// 着地音
	if(_seLanding)						// 着地音があれば
	{
		_seLanding->Stop();				// 停止
		gSndServer.Del(_seLanding);		// サウンドサーバーから削除
	}
	// ダッシュ音
	if(_seDash)						// ダッシュ音があれば
	{
		_seDash->Stop();				// 停止
		gSndServer.Del(_seDash);		// サウンドサーバーから削除
	}
	// 歩き音
	if(_seWork)						// 歩き音があれば
	{
		_seWork->Stop();				// 停止
		gSndServer.Del(_seWork);		// サウンドサーバーから削除
	}
}

// 入力
void CharaBase::Input()
{
	// 基底クラスでは何もしない
}

// 計算
void CharaBase::Process()
{
	// 基底クラスでは何もしない
}

// 描画
void CharaBase::Draw(MATRIX mView)
{
	// 基底クラスでは何もしない
}

// キャラのモーション変更
void CharaBase::ChangeMotion(int motion) 
{
	// モーションが変わったら、モーションカウントとアニメーションカウントをリセット
	if(_motId != motion)		// モーションが変わったら
	{
		_motId = motion;		// モーションIDを変更
		_motcnt = 0;			// モーションカウントをリセット
		_animcnt = 0;			// アニメーションカウントをリセット
	}
}

// tblFrame[] の配列番号を、frameIdで調べる
int CharaBase::SearchFrame(int frameId)
{
	int n = 0;
	// 配列の最後まで調べる
	while (tblFrame[n].frameId != -1)			// 最後まで来たら終了
	{
		if(tblFrame[n].frameId == frameId)		// 指定されたframeIdと一致したら
		{
			// 見つかった。[n]が配列番号
			return n;
		}
		n++;
	}
	// 見つからなかった（本来来てはいけない）
	return -1;
}

// キャラのフレームから当たり判定を取り出す
MYRECT CharaBase::GetHitRectFromFrame(int frameId, int hitrectIndex, int cx, int cy, int mirror_lr)
{
	MYRECT rc = { 0, 0, 0, 0 };																// 当たり判定矩形
	int type = tblFrame[frameId].hit[hitrectIndex].type;									// 当たり判定のタイプ
	// 当たり判定のタイプを調べる
	if(type != PLAYER_HITRECT_TYPE_NONE)													// 当たり判定がある場合
	{
		int x, y, w, h;
		w = tblFrame[frameId].hit[hitrectIndex].hw;											// 幅
		h = tblFrame[frameId].hit[hitrectIndex].hh;											// 高さ
		// 左右反転を考慮して、当たり判定矩形の左上座標を計算
		if(mirror_lr == 0)																	// 左右反転していない場合
		{
			x = cx - tblFrame[frameId].cx;													// 左右反転していない場合のX座標
			y = cy - tblFrame[frameId].cy;													// 左右反転していない場合のY座標
			x = x + tblFrame[frameId].hit[hitrectIndex].hx;									// 左右反転していない場合のX座標
			y = y + tblFrame[frameId].hit[hitrectIndex].hy;									// 左右反転していない場合のY座標
		}
		else
		{
			x = cx - (tblFrame[frameId].w - tblFrame[frameId].cx);							// 左右反転している場合のX座標
			y = cy - tblFrame[frameId].cy;													// 左右反転している場合のY座標
			x = x + (tblFrame[frameId].w - tblFrame[frameId].hit[hitrectIndex].hx) - w;		// 左右反転している場合のX座標
			y = y + tblFrame[frameId].hit[hitrectIndex].hy;									// 左右反転している場合のY座標
		}
		rc.x = x;																			// 左上X座標
		rc.y = y;																			// 左上Y座標
		rc.w = w;																			// 幅
		rc.h = h;																			// 高さ
	}
	return rc;																				// 当たり判定矩形を返す
}

// キャラの地形/キャラ当たり判定を取り出す
MYRECT CharaBase::GetHitRectFromChara()
{
	MYRECT rc = { 0, 0, 0, 0 };						// 当たり判定矩形

	rc.w = _rect.w;									// 幅
	rc.h = _rect.h;									// 高さ
	rc.x = static_cast<int>(_pos.x + _rect.x);		// 左上X座標
	rc.y = static_cast<int>(_pos.y + _rect.y);		// 左上Y座標

	return rc;										// 当たり判定矩形を返す
}

// 弾の初期位置と向きを設定
void CharaBase::SetBullet(float x, float y, int arrow)
{
	_arrow = arrow;				// 向きを設定
	_use = true;				// 使用中にする
	_pos.x = x;					// X座標を設定
	_pos.y = y;					// Y座標を設定
	_useDirection = false;		// 方向ベクトルを使用しない
}

// 方向ベクトルを設定
void CharaBase::SetDirection(float dirX, float dirY)
{
	// 方向ベクトルを設定
	_dirX = dirX;				// X方向ベクトル
	_dirY = dirY;				// Y方向ベクトル
	_useDirection = true;		// 方向ベクトルを使用する
}