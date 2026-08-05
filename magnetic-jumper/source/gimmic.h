#pragma once
#include "charabase.h"

class SceneGameMain; // 前方宣言

class Gimmic : public CharaBase
{
public:
    Gimmic(SceneGameMain* scene);
    virtual ~Gimmic();

	virtual void Input() override;
    virtual void Process() override;
    virtual void Draw(MATRIX mView) override;

    // --- 追加: ギミックの移動量取得メソッド ---
    int GetMoveX() const { return _moveX; }
    int GetMoveY() const { return _moveY; }

    void SetMoveX(int x) { _moveX = x; }
    void SetMoveY(int y) { _moveY = y; }

	void SetMoveRange(float minX, float maxX, float minY, float maxY);// 移動範囲を設定するメソッド

protected:
    int _cgGimmick[_PT_GIMMICK_ALLNUM_];// ギミック画像
    int _moveX = 0; // フレームごとのX移動量
    int _moveY = 0; // フレームごとのY移動量
    SceneGameMain* _sceneGameMain;

    // --- 追加: 上下移動用変数 ---
    int _arrowY = 1; // 上下移動方向（1:下, -1:上）
    int _speedY = 1; // 上下移動速度（ゆっくり）
    float _baseY = 0; // 初期Y座標

    float _minX;
	float _maxX;
    float _minY;
	float _maxY;

    // --- 追加: 移動切り替え用タイマー ---
    int _timer = 0; // 経過フレーム数
    int _switchInterval = 3600; // 60秒（60FPS×60）で切り替え
};

