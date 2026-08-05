#include "goal.h"
#include "player.h"
#include "mydraw.h"
#include "gamemain.h"
#include "scenegamemain.h"
#include "scenegamestageclear.h"

// コンストラクタ
Goal::Goal()
{
    _pos = VGet(0, 0, 0);                                                                               // 座標
	_rect = { 0, 0, 192, 352 };                                                                         // 当たり判定矩形初期化

	// ゴール画像の初期化
    for(int i = 0; i < AnimFrame; i++)
    {
		_cgGoalFrames[i] = -1;                                                                          // ゴール画像を初期化
    }

	LoadDivGraph("res/animation/GoalPoint.png", AnimFrame, AnimFrame, 1, 192, 352, _cgGoalFrames);      // ゴール画像を分割して読み込み

	_animFrame = 0;                                                                                     // アニメーションフレーム初期化
	_animWait = 2;                                                                                      // アニメーションの待機時間
	_animCnt = 0;                                                                                       // アニメーションカウントの初期化

}
// デストラクタ
Goal::~Goal()
{
	// ゴール画像の解放
    for (int i = 0; i < AnimFrame; ++i)
    {
		// ゴール画像が有効な場合に削除
		if(_cgGoalFrames[i] != -1)             // ゴール画像が有効な場合
        {
			DeleteGraph(_cgGoalFrames[i]);      // ゴール画像を削除
			_cgGoalFrames[i] = -1;              // ゴール画像を無効化
        }
    }
}

// 計算処理
void Goal::Process()
{
	// アニメーション処理
	if(_animCnt++ >= _animWait)                        // アニメーションカウントが待機時間を超えた場合
    {
		_animCnt = 0;                                   // アニメーションカウントをリセット
		_animFrame = (_animFrame + 1) % AnimFrame;		// アニメーションフレームを進め、最大フレーム数でループさせる
    }
}

// 描画処理
void Goal::Draw(Player* player, const MATRIX& mView)
{
	const int handle = _cgGoalFrames[_animFrame];											// ゴール画像を取得
	// ハンドルが無効な場合は描画しない
	if(handle == -1)																		// ゴール画像が無効な場合
	{
		return;																				// 描画しない
	}
    VECTOR world = VGet(static_cast<float>(_pos.x), static_cast<float>(_pos.y), 0.0f);		// ワールド座標
	MyDrawModiGraph(mView, world, 1.f, 0.f, _rect.w, _rect.h, handle);						// ゴール画像を描画
}