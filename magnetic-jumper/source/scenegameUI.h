/*********************************************************************/
//* \file   scenegameUI.h
// * \brief  UIクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#pragma once
#include "charabase.h"

class Player;							// プレイヤークラスへの前方宣言


class SceneGameUI : public CharaBase
{
public:
	SceneGameUI();						// コンストラクタ
	virtual ~SceneGameUI();				// デストラクタ
	virtual void Process();				// 計算処理
	virtual void Draw(Player* player);	// 描画処理

protected:

	Player* _player;					//プレイヤー
};

