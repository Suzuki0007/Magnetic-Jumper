#pragma once
#include "bossbase.h"

class SceneGameMain; // 前方宣言

class Boss3 : public BossBase
{
	public:
	Boss3(SceneGameMain* scene);			// コンストラクタ
	virtual ~Boss3();	// デストラクタ
	virtual void Input()override;	// 入力
	virtual void Process()override;	// 計算
	virtual void Draw(MATRIX mView)override;	// 描画
	

	auto GetbulletDirX3() const { return _bulletDirX3; } // 弾の方向ベクトルX成分を取得
	auto GetbulletDirY3() const { return _bulletDirY3; } // 弾の方向ベクトルY成分を取得
	void SetbulletDirX3(float dirX3) { _bulletDirX3 = dirX3; } // 弾の方向ベクトルX成分を設定
	void SetbulletDirY3(float dirY3) { _bulletDirY3 = dirY3; } // 弾の方向ベクトルY成分を設定


	
	void SetBoss3Damage(); // ダメージ処理
	
protected:

	float _bulletDirX3; // 弾の方向ベクトルX成分
	float _bulletDirY3; // 弾の方向ベクトルY成分
	SceneGameMain* _scenegamemain;
};

