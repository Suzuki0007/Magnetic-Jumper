#include "item.h"
#include "mydraw.h"
#include "gamemain.h"

Item::Item(SceneGameMain* scene) : CharaBase(), _scenegamemain(scene)
{
	_pos = VGet(0, 0, 0);																	// 基点 = 中心
	_rect = { 0, 0, 96, 96 };																// 幅高 96 の中心配置

	// アイテム画像全ての画像読み込み
	for(int i = 0; i < kAnimFrames; ++i)
	{
		_cgItem[i] = -1;																	// アイテム画像の初期化
	}

	LoadDivGraph("res/animation/Healx.png", kAnimFrames, kAnimFrames, 1, 96, 96, _cgItem);	// 60 コマ分割でロード（横 60, 縦 1, 各 64x64）

	_animFrame = 0;																			// アニメーションの現在のフレーム
	_animWait = 2;																			// 何フレーム待つか
	_animCnt = 0;																			// アニメーションのカウンタ
	_maxhp = 1;																				// 最大体力
	_hp = _maxhp;																			// 体力
	_respawnDelay = 600;																	// 復活までのフレーム(初期値600)
	_respawnTimer = 0;																		// 残り復活カウント
	_use = true;																			// 使用中かどうか
	_debugViewCollision = 0;																// デバック用
	_itemse = new SoundItemSE("res/se/SE_Heal.mp3", "itemget");								// アイテムの効果音
}

Item::~Item()
{
	if(_itemse)				// 効果音が有効なら
	{
		_itemse->Stop();	// 効果音を止める
		delete _itemse;		// 効果音を削除する
		_itemse = nullptr;	// 念のため効果音を無効化 
	}

	// アイテム画像を削除
	for(int i = 0; i < kAnimFrames; ++i)
	{
		// グラフィックが有効なら削除する
		if(_cgItem[i] != -1)
		{
			DeleteGraph(_cgItem[i]); _cgItem[i] = -1;	// グラフィックを削除 
		}
	}
}

void Item::Input()
{
	if(gPad._trg & PAD_INPUT_4)
	{	// [a]キーでコリジョン表示切替
		_debugViewCollision = 1 - _debugViewCollision;	// 0と1を入れ替える
	}
}

void Item::OnPicked(bool playSE)
{
	if(_hp == 0) return;// 既に消滅中なら無視

	// 消える
	_hp = 0;							// 体力を0にする
	_use = false;						// 使用中フラグをfalseにする
	_respawnTimer = _respawnDelay;		// 復活カウントをセット

	//エフェクトを発生させる
	int effectMot = PT_EFFECT_ALL_LIFE;										// ライフエフェクト
	_scenegamemain->AddLifeEffect(VGet(_pos.x, _pos.y, 0.0f), effectMot);	// エフェクトを追加

	// 効果音は Scene 側で鳴らすか、ここで鳴らすか制御可能にした
	if(playSE && _itemse)
	{
		_itemse->Play(); // 効果音を鳴らす（1度だけ）
	}
}

void Item::Process()
{
	// 非表示（取得済み）ならリスポーン処理のみ行う
	if(!_use || _hp <= 0)
	{
		// タイマーが立っていればカウントダウン
		if(_respawnTimer > 0)
		{
			_respawnTimer--;		// カウントダウン

			// タイマーが0になったら復活
			if(_respawnTimer == 0)
			{
				// 復活
				_hp = _maxhp;		// 体力を回復
				_use = true;		// 使用中フラグをtrueにする

				if(_itemse)
				{
					_itemse->Stop();				// 効果音が鳴りっぱなしなら止める
				}
			}
		}
		return;
	}
	// アニメーション更新
	if(_animCnt++ >= _animWait)
	{
		_animCnt = 0;										// カウンタをリセット
		_animFrame = (_animFrame + 1) % kAnimFrames;		// フレームを進める
	}
}



void Item::Draw(MATRIX mView)
{
	// _use が false なら当たり判定も描画も行わない
	if(!_use || _hp <= 0)
	{
		return;
	}

	int handle = _cgItem[_animFrame];// 現在のアニメーションフレームのアイテム画像
	if(handle == -1)
	{
		return;		// 画像が無効なら描画しない
	}

	VECTOR world = VGet(_pos.x + _rect.w / 2.0f, _pos.y + _rect.h / 2.0f, 0.0f);	// ワールド座標の基点 = 中心
	MyDrawModiGraph(mView, world, 1.f, 0.f, _rect.w, _rect.h, handle);				// 描画

}