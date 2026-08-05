#include "gamemain.h"
#include "global.h"


//コンストラクタ
Global::Global()
{
	_isLoading = 1;						// 読み込み中フラグを初期化(1=読み込み中, 0=読み込み完了)
	_life			  = nullptr;		// ライフクラス
	_sitem			  = nullptr;		// スコアアイテムクラス
	_item			  = nullptr;		// アイテムクラス
	_goal			  = nullptr;		// ゴールクラス
	_dfloor			  = nullptr;		// ダメージ床クラス
	_checkpoint		  = nullptr;		// チェックポイントクラス
	_lifeeffect		  = nullptr;		// ライフエフェクトクラス
	_sitemeffect	  = nullptr;		// スコアアイテムエフェクトクラス
	_bossstrike		  = nullptr;		// ボスストライクエフェクトクラス
	_enemyslasheffect = nullptr;		// エネミースラッシュエフェクトクラス
	_enemydeatheffect = nullptr;		// エネミーデスエフェクトクラス
	_kickeffect		  = nullptr;		// キックエフェクトクラス
	_jumpeffect		  = nullptr;		// ジャンプエフェクトクラス
	_dashingeffect	  = nullptr;		// ダッシュエフェクトクラス
	_damageeffect	  = nullptr;		// ダメージエフェクトクラス
	_landingeffect	  = nullptr;		// 着地エフェクトクラス
	_dasheffect		  = nullptr;		// ダッシュエフェクトクラス
	_endingScenario	  = nullptr;		// エンディングシナリオクラス
	_openingScenario  = nullptr;		// オープニングシナリオクラス
	_gameclear		  = nullptr;		// ゲームクリアクラス
	_stageclear		  = nullptr;		// ステージクリアクラス
	_player			  = nullptr;		// プレイヤークラス
	_enemy1NoMove	  = nullptr;		// エネミー1動かないクラス
	_bossBullet		  = nullptr;		// ボスの弾クラス
	_boss3			  = nullptr;		// ボス3クラス
	_boss2			  = nullptr;		// ボス2クラス
	_boss1			  = nullptr;		// ボス1クラス
	_bullet			  = nullptr;		// エネミーの弾クラス
	_enemy			  = nullptr;		// エネミークラス
	_enemy2			  = nullptr;		// エネミー2クラス
	_gameMain		  = nullptr;		// ゲームメインクラス
	_middleScenario   = nullptr;		// 中間シナリオクラス
	_launchPad		  = nullptr;		// 発射台クラス
}

// デストラクタ
Global::~Global()
{
	// 何もしない
}

// 更新処理
void Global::Process()
{
	// 何もしない
}

// 描画処理
void Global::Draw()
{
	// 何もしない
}

// 非同期読み込み
void Global::Load()
{
	_openingScenario  = new SceneGameOpeningScenario();		// オープニングシナリオのコンストラクタ
	_gameMain		  = new SceneGameMain(1);				// ゲームメイン1のコンストラクタ
	_gameMain		  = new SceneGameMain(2);				// ゲームメイン2のコンストラクタ
	_gameMain		  = new SceneGameMain(3);				// ゲームメイン3のコンストラクタ
	_life			  = new Life();							// ライフクラスのコンストラクタ
	_item			  = new Item(nullptr);					// アイテムクラスのコンストラクタ
	_dfloor			  = new Dfloor();						// ダメージ床クラスのコンストラクタ
	_checkpoint		  = new CheckPoint();					// チェックポイントクラスのコンストラクタ
	_lifeeffect		  = new LifeEffect();					// ライフエフェクトクラスのコンストラクタ
	_sitemeffect	  = new SitemEffect();					// スコアアイテムエフェクトクラスのコンストラクタ
	_sitem			  = new Sitem();						// スコアアイテムクラスのコンストラクタ
	_goal			  = new Goal();							// ゴールクラスのコンストラクタ
	_bossstrike		  = new BossStrike();					// ボスストライクエフェクトクラスのコンストラクタ
	_enemyslasheffect = new EnemySlashEffect();				// エネミースラッシュエフェクトクラスのコンストラクタ
	_enemydeatheffect = new EnemyDeathEffect();				// エネミーデスエフェクトクラスのコンストラクタ
	_kickeffect		  = new KickEffect();					// キックエフェクトクラスのコンストラクタ
	_jumpeffect		  = new JumpEffect();					// ジャンプエフェクトクラスのコンストラクタ
	_dashingeffect	  = new DashingEffect();				// ダッシュエフェクトクラスのコンストラクタ
	_damageeffect	  = new DamageEffect();					// ダメージエフェクトクラスのコンストラクタ
	_landingeffect	  = new LandingEffect();				// 着地エフェクトクラスのコンストラクタ
	_dasheffect		  = new Dasheffect(nullptr, 0);			// ダッシュエフェクトクラスのコンストラクタ
	_endingScenario   = new SceneGameEndingScenario(0);		// エンディングシナリオのコンストラクタ
	_gameclear		  = new SceneGameClear();				// ゲームクリアのコンストラクタ
	_stageclear		  = new SceneGameStageClear(0);			// ステージクリアのコンストラクタ
	_player			  = new Player(nullptr);				// プレイヤークラスのコンストラクタ
	_boss3			  = new Boss3(nullptr);					// ボス3クラスのコンストラクタ
	_boss2			  = new Boss2(nullptr);					// ボス2クラスのコンストラクタ
	_boss1			  = new Boss1(nullptr);					// ボス1クラスのコンストラクタ
	_bossBullet		  = new BossBullet();					// ボスの弾クラスのコンストラクタ
	_bullet			  = new Bullet();						// エネミーの弾クラスのコンストラクタ
	_enemy1NoMove	  = new Enemy1NoMove(nullptr);			// エネミー1動かないクラスのコンストラクタ
	_enemy			  = new Enemy(nullptr);					// エネミークラスのコンストラクタ
	_enemy2			  = new Enemy2(nullptr);				// エネミー2クラスのコンストラクタ
	_launchPad		  = new LaunchPad();					// 発射台クラスのコンストラクタ
}

// 読み込みが完了したかを確認する
int Global::IsLoadFinish()
{
	// 非同期読み込みが完了しているか確認
	if(GetASyncLoadNum() > 0)
	{
		return 0;			// 読み込みが完了していない
	}

	return 1;				// 読み込みが完了した
}
