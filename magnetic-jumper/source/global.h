#pragma once
#include "scenebase.h"
#include "life.h"
#include "sItem.h"
#include "item.h"
#include "goal.h"
#include "dfloor.h"
#include "checkpoint.h"
#include "lifeeffect.h"
#include "sitemeffect.h"
#include "bossstrike.h"
#include "enemyslasheffect.h"
#include "enemydeatheffect.h"
#include "kickeffect.h"
#include "jumpeffect.h"
#include "dashingeffect.h"
#include "damageeffect.h"
#include "landingeffect.h"
#include "dasheffect.h"
#include "scenegameendingscenario.h"
#include "scenegameopeningscenario.h"
#include "scenegameclear.h"
#include "scenegamestageclear.h"
#include "player.h"
#include "enemy1nomove.h"
#include "bossbullet.h"
#include "boss3.h"
#include "boss2.h"
#include "boss1.h"
#include "bullet.h"
#include "enemy.h"
#include "enemy2.h"
#include "scenegamemain.h"
#include "scenegamemiddlescenario.h"
#include "launchpad.h"

class Global : public SceneBase
{
public:
	explicit Global();																// コンストラクタ
	virtual ~Global();																// デストラクタ
	virtual void Process();															// 処理
	virtual void Draw();															// 描画

	void Load();																	// 非同期読み込み
	int IsLoadFinish();																// 読み込みが完了したかを確認する

protected:
	int _isLoading;																	// 読み込み中フラグ(1=読み込み中, 0=読み込み完了)

	Life* _life;																	// ライフクラス
	Sitem* _sitem;																	//　スコアアイテムクラス
	Item* _item;																	// アイテムクラス
	Goal* _goal;																	// ゴールクラス
	Dfloor* _dfloor;																// ダメージ床クラス
	CheckPoint* _checkpoint;														// チェックポイントクラス
	LifeEffect* _lifeeffect;														// ライフエフェクトクラス
	SitemEffect* _sitemeffect;														// スコアアイテムエフェクトクラス
	BossStrike* _bossstrike;														// ボスストライクエフェクトクラス
	EnemySlashEffect* _enemyslasheffect;											// エネミースラッシュエフェクトクラス
	EnemyDeathEffect* _enemydeatheffect;											// エネミーデスエフェクトクラス
	KickEffect* _kickeffect;														// キックエフェクトクラス
	JumpEffect* _jumpeffect;														// ジャンプエフェクトクラス
	DashingEffect* _dashingeffect;													// ダッシュエフェクトクラス
	DamageEffect* _damageeffect;													// ダメージエフェクトクラス
	LandingEffect* _landingeffect;													// 着地エフェクトクラス
	Dasheffect* _dasheffect;														// ダッシュエフェクトクラス
	SceneGameEndingScenario* _endingScenario;										// エンディングシナリオクラス
	SceneGameOpeningScenario* _openingScenario;										// オープニングシナリオクラス
	SceneGameClear* _gameclear;														// ゲームクリアクラス
	SceneGameStageClear* _stageclear;												// ステージクリアクラス
	Player* _player;																// プレイヤークラス
	Enemy1NoMove* _enemy1NoMove;													// エネミー1動かないクラス
	BossBullet* _bossBullet;														// ボスの弾クラス
	Boss3* _boss3;																	// ボス3クラス
	Boss2* _boss2;																	// ボス2クラス
	Boss1* _boss1;																	// ボス1クラス
	Bullet* _bullet;																// エネミーの弾クラス
	Enemy* _enemy;																	// エネミークラス
	Enemy2* _enemy2;																// エネミー2クラス
	SceneGameMain* _gameMain;														// ゲームメインクラス
	SceneGameMiddleScenario* _middleScenario;										// 中間シナリオクラス
	LaunchPad* _launchPad;															// 発射台クラス
};