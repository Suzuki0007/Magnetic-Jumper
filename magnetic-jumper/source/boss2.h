#pragma once
#include "bossbase.h"

class SceneGameMain; // 前方宣言

class Boss2 : public BossBase
{
public:
	Boss2(SceneGameMain* scene);			// コンストラクタ
	virtual ~Boss2();	// デストラクタ
	virtual void Input()override;	// 入力
	virtual void Process()override;	// 計算
	virtual void Draw(MATRIX mView)override;	// 描画
	
	auto GetbulletDirX2() const { return _bulletDirX2; } // 弾の方向ベクトルX成分を取得
	auto GetbulletDirY2() const { return _bulletDirY2; } // 弾の方向ベクトルY成分を取得
	void SetbulletDirX2(float dirX2) { _bulletDirX2 = dirX2; } // 弾の方向ベクトルX成分を設定
	void SetbulletDirY2(float dirY2) { _bulletDirY2 = dirY2; } // 弾の方向ベクトルY成分を設定

	auto GetWaitTimer2() const { return _waitTimer; } // 待機時間カウンタを取得
	void SetWaitTimer2(int timer) { _waitTimer = timer; } // 待機時間カウンタを設定
	auto GetWaitTimerMax2() const { return _waitTimerMax; } // 待機時間の最大値を取得
	void SetWaitTimerMax2(int timerMax) { _waitTimerMax = timerMax; } // 待機時間の最大値を設定

	void SetBoss2Damage(); // ダメージ処理
protected:

	float _bulletDirX2; // 弾の方向ベクトルX成分
	float _bulletDirY2; // 弾の方向ベクトルY成分
	SceneGameMain* _scenegamemain;
};

