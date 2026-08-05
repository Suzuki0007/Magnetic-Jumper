#pragma once
#include "scenebase.h"

class SceneTeamLogo : public SceneBase
{
public:

	explicit SceneTeamLogo();			// コンストラクタ
	virtual ~SceneTeamLogo();			// デストラクタ

	virtual void Input() override;		// 入力
	virtual void Process() override;	// 処理
	virtual void Draw() override;		// 描画

protected:
	int _cgbg;							//背景画像
};

