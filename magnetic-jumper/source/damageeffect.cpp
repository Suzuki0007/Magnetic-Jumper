#include "damageeffect.h"
#include "framedata.h"
#include "motiondata.h"
#include "DxLib.h"

// コンストラクタ
DamageEffect::DamageEffect() 
{
	_pos = VGet(0, 0, 0);																					// 配置座標
	_use = false;																							// 使用中ならtrue, 使用していないならfalse
	_motcnt = 0;																							// モーションカウンタ
	_animcnt = 0;																							// アニメーションカウンタ
	_motId = PT_EFFECT_ALL_DAMAGED;																			// モーションID
	
	LoadDivGraph("res/Effect/Damage_Full.png", 11, 11, 1, 1920, 1080, &_cgEffect[PT_EFFECT_DAMAGED]);		// ダメージエフェクト画像の読み込み
}

// デストラクタ
DamageEffect::~DamageEffect() 
{
	// 何もしない
}

// 処理
void DamageEffect::Process()
{
	int motChg = -1;														// モーション変更 -1なら変更なし
	// モーションID
	switch(_motId)
	{
		case PT_EFFECT_ALL_DAMAGED:											//ダメージエフェクト
		{
			motChg = -1;													// 変更なし
			break;
		}
	}

	// モーションは変更されないか？
	if(motChg == -1 || motChg == _motId)
	{
		_animcnt++;															// アニメーションカウンタを進める
		// アニメーションカウンタがフレーム数を超えたか？
		if(_animcnt >= tblMotion[_motId].item[_motcnt].frameCnt)
		{
			_motcnt++;														// モーションカウンタを進める
			_animcnt = 0;													// アニメーションカウンタを0に戻す
			int loop = 1;													// ループ用
			// ループするか？
			while(loop == 1)
			{
				switch(tblMotion[_motId].item[_motcnt].frameId)				// どのモーションコマンドか？
				{
					case CHARA_MOTION_CMD_DELETE:							// エフェクト削除
					{
						_use = false;										// 使用しない
						loop = 0;											// ループ終了
						break;
					}
					default:												// デフォルト
					{
						loop = 0;											//	ループ終了
					}
				}
			}
		}
	}

	// モーション変更があるか？
	if(motChg != -1 && motChg != _motId)
	{
		ChangeMotion(motChg);												// モーション変更
	}
}

// 描画
void DamageEffect::Draw()
{
	// 使っているかどうか？
	if(!_use)
	{
		return;																// 使用されていなければ何もしない
	}

	int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);		// フレームIDを取得
	// フレームが見つからないか？
	if(frameId == -1) 
	{
		return;																// 見つからなければ何もしない
	}

	int cgId = tblFrame[frameId].cgId;										// 画像IDを取得

	int x, y;
	// 左右反転するか？
	if(tblMotion[_motId].mirror_lr == 0)
	{
		_pos.x = 0;															// X座標
		_pos.y = 0;															// Y座標
		// しない
		x = static_cast<int>(_pos.x - tblFrame[frameId].cx);				// X座標
		y = static_cast<int>(_pos.y - tblFrame[frameId].cy);				// Y座標
		
		DrawGraph(x, y, _cgEffect[cgId], TRUE);								// 描画
	}
}