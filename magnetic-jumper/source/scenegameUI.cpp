/*********************************************************************/
// * \file   scenegameUI.cpp
// * \brief  UIのクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#include "scenegameUI.h"
#include "player.h"

// コンストラクタ
SceneGameUI::SceneGameUI()
{
	_pos = VGet(0, 0, 0);		// 座標
	_rect = { 0, 0, 0, 0 };		// 当たり判定矩形
	_player = nullptr;			// プレイヤー初期化
}

// デストラクタ
SceneGameUI::~SceneGameUI()
{
	//何もしない
}

// 更新処理
void SceneGameUI::Process()
{
	// 何もしない
}

// 描画処理
void SceneGameUI::Draw(Player* player)
{
	// 何もしない
}