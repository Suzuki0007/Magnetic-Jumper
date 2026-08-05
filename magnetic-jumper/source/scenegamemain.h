#pragma once
#include "SceneBase.h"
#include "scenegamemenu.h"
#include "charabase.h"
#include "framedata.h"
#include "motiondata.h"
#include "MapData.h"
#include "Camera.h"
#include "dasheffect.h"
#include "jumpeffect.h"
#include "damageeffect.h"
#include "landingeffect.h"
#include "dashingeffect.h"
#include "kickeffect.h"
#include "enemyslasheffect.h"
#include "enemydeatheffect.h"
#include "bossstrike.h"
#include "lifeeffect.h"
#include "sitemeffect.h"
#include "sounditemvoice.h"
#include "gimmic.h"
#include "checkpoint.h"
#include "enemybase.h"
#include "launchpad.h"
#include "TiledMap.h"
#include "TiledJson.h"
#include "bullet.h"
#include "bossbullet.h"
#include "sitem.h"
#include <vector>



class Player;																				// プレイヤークラスの前方宣言
class Life;																					// ライフクラスの前方宣言
class Goal;																					// ゴールクラスの前方宣言
class BossBase;																				// ボスベースクラスの前方宣言
class Enemy;																				// エネミークラスの前方宣言
class Enemy2;																				// エネミー2クラスの前方宣言
class Enemy1NoMove;																			// エネミー1動かないクラスの前方宣言
class Boss1;																				// ボス1クラスの前方宣言
class Boss2;																				// ボス2クラスの前方宣言
class Boss3;																				// ボス3クラスの前方宣言
class Item;																					// アイテムクラスの前方宣言
class Dfloor;																				// ダメージ床クラスの前方宣言

namespace
{
	static constexpr auto BG_NUM1 = 4;														// 1ステージ目の背景画像の数
	static constexpr auto BG_NUM2 = 2;														// 2ステージ目の背景画像の数
}

class SceneGameMain : public SceneBase
{
public:
	// ステージング状態
	enum class Staging
	{
		STAGE_NONE,																			// ステージ無し
		STAGE_START,																		// ステージ開始
	};

	// 死亡フェード状態
	enum class DeathFadeState
	{
		DEATH_FADE_NONE,																	// フェード無し
		DEATH_FADE_OUT,																		// フェードアウト中
		DEATH_FADE_WAIT,																	// フェードアウト完了待ち
		DEATH_FADE_IN,																		// フェードイン中
	};

	explicit SceneGameMain(int stageNo);													// コンストラクタ
	virtual ~SceneGameMain();																// デストラクタ

	void Input() override;																	// 入力処理
	void ProcessCharacter();																// キャラクター処理
	void ProcessChara();																	// キャラ共通処理
	void ProcessEventBox();																	// イベントボックス処理
	void Process() override;																// 計算処理
	void Draw() override;																	// 描画処理
	void DrawChara(MATRIX mView);															// キャラ描画処理
	void DrawEventBox();																	// イベントボックス描画処理
	void ProcessStaging();																	// ステージング処理

	int CheckPlayerMove(int mx, int my);													// プレイヤーの移動チェック
	void PushOutPlayerFromDfloor(Player* player, Dfloor* dfloor);							// プレイヤーをダメージ床から押し出す

	bool IsGameOver();																		// ゲームオーバー判定

	void AddDashEffect		(VECTOR pos, int arrow, int motId);								// 歩きエフェクト追加
	void AddJumpEffect		(VECTOR pos, int arrow, int motId);								// ジャンプエフェクト追加
	void AddDamageEffect	(VECTOR pos, int motId);										// ダメージエフェクト追加
	void AddLandingEffect	(VECTOR pos, int arrow, int motId);								// 着地エフェクト追加
	void AddDashingEffect	(DashingEffect* dashingeffect);									// ダッシュエフェクト追加
	void AddEnemySlashEffect(VECTOR pos, int arrow, int motId);								// エネミースラッシュエフェクト追加
	void AddEnemyDeathEffect(VECTOR pos, int arrow, int motId);								// エネミーデスエフェクト追加
	void AddBossStrikeEffect(VECTOR pos, int arrow, int motId);								// ボスストライクエフェクト追加
	void AddEnemyBullet		(Bullet* bullet);												// エネミーの弾追加
	void AddBossBullet		(BossBullet* bullet);											// ボスの弾追加
	void AddKickEffect		(KickEffect* kickeffect);										// キックエフェクト追加
	void AddLifeEffect		(VECTOR pos, int motId);										// ライフエフェクト追加
	void AddSitemEffect		(VECTOR pos, int motId);										// スコアアイテムエフェクト追加
	void CleanUpEffect();																	// エフェクトの削除

	void MagnetAttack();// 磁石攻撃処理

	// 当たり判定関連
	void HitCheckPlayerEnemyBase(Player* player, EnemyBase* enemy) const;					// プレイヤーとエネミーの当たり判定
	void HitCheckPlayerBossBase(Player* player, BossBase* boss) const;						// プレイヤーとボスの当たり判定
	void HitCheckPlayerItem(Player* player, Item* item)const;								// プレイヤーとアイテムの当たり判定
	void HitCheckPlayerSitem(Player* player, Sitem* sitem);									// プレイヤーとスコアアイテムの当たり判定
	void HitCheckPlayerDfloor(Player* player, Dfloor* dfloor)const;							// プレイヤーとダメージ床の当たり判定
	//void HitCheckPlayerGoal(Player* player, Goal* goal) const;								// プレイヤーとゴールの当たり判定
	void HitCheckPlayerCheckpoint(Player* player, CheckPoint* checkPoint);					// プレイヤーとチェックポイントの当たり判定
	void HitCheckEnemy1Player(Enemy* enemy, Player* player) const;							// エネミー1とプレイヤーの当たり判定
	void HitCheckPlayerGoal(Player* player, Goal* goal);									//　プレイヤーとゴールの当たり判定
	void HitCheckPlayerEnemy2Bullet(Player* player, std::vector<Bullet*>& bullet) const;	// プレイヤーとエネミーの弾の当たり判定
	void HitCheckPlayerBossBullet(Player* player, std::vector<BossBullet*>& bullet) const;  // プレイヤーとボスの弾の当たり判定
	void HitCheckPlayerLaunchPad(Player* player, LaunchPad* launchPad) const;				// プレイヤーと発射台の当たり判定
	bool CheckBulletMapCollision(Bullet* bullet, float mx, float xy) const;					// 弾とマップの当たり判定
	
	//バレット処理
	void ProcessBullet(std::vector<Bullet*>& bullet);										// エネミー弾の処理
	void ProcessBossBullet(std::vector<BossBullet*>& bossbullet) const;						// ボス弾の処理
	
	//索敵範囲の当たり判定
	void HitCheckPlayerSearchCircleEnemy(Player* player, Enemy* enemy) const;				// プレイヤーとエネミーの索敵範囲
	void HitCheckPlayerSearchCircleEnemy2(Player* player, Enemy2* enemy2) const;			// プレイヤーとエネミー2の索敵範囲
	void HitCheckPlayerSearchCircleBoss1(Player* player, Boss1* boss1) const;				// プレイヤーとボス1の索敵範囲
	void HitCheckPlayerSearchCircleBoss2(Player* player, Boss2* boss2) const;				// プレイヤーとボス2の索敵範囲
	void HitCheckPlayerSearchCircleBoss3(Player* player, Boss3* boss3) const;				// プレイヤーとボス3の索敵範囲

	void DelayChipErase();																	// チップ消去遅延処理

	void HitDamageChip();																	// チップのダメージ処理
	void StartCameraShake(int duration, float amplitude);									// カメラシェイク開始

	void UpdateCameraShake();																// カメラシェイク更新

	Player* GetPlayer() const { return _player; }											// プレイヤー取得
	MapData* GetMapData() const { return _mapData; }										// マップデータ取得

	void RespawnPlayer();																	// プレイヤーのリスポーン処理
	void CheckPlayerWorldBounds(Player* player);											// プレイヤーのワールド外判定処理
	void CheckEnemyWorldBounds(EnemyBase* enemy);											// エネミーのワールド外判定処理

protected:
	int	_stageno;																			// ステージ番号
	int _cgstageBg;																			// ミッションスタート画像
	int _gamePause;																			// ゲームポーズ
	Staging _start;																			// ゲームを始めるかどうか

	int	_cgBg1[BG_NUM1];																	// 1ステージ目の複数背景画像
	int _cgBg2;																				// 2ステージ目の背景画像
	int	_cgBg3;																				// 3ステージ目の背景画像
	int	_cgBg4[BG_NUM2];																	// 3ステージ目の複数背景画像

	int	_cgChara[_PT_PLAYER_ALLNUM_];														// プレイヤー画像
	int _JumpIcon;																			// ジャンプアイコン
	int _bg_sky_size_w;																		// 1ステージ目の背景幅
	int _bg_sky_size_h;																		// 1ステージ目の背景高さ
	int _bgSize_w;																			// 3ステージ目の背景幅
	int _bgSize_h;																			// 3ステージ目の背景高さ
	int _cgMenu;																			// メニュー画像
	int _menuX;																				// メニューX座標
	int _menuY;																				// メニューY座標
	int _moveY;																				// プレイヤーカメラのY軸移動量
	int _damageCnt;																			// ダメージを受けた後の無敵時間カウント
	int _event_cnt;																			// イベントカウント
	int _event_cnt_max;																		// イベントカウント最大値
	int _startInputDelay;																	// ステージ開始時の入力遅延
	int	_hitStopCnt;																		// ヒットストップカウント
	int _event_box_id;																		// 現在のイベントボックスID
	int _startTimer;																		// ステージ開始時の時間
	bool _event_flag;																		// イベント発生フラグ

	// イベント画像
	int _CGevent0;																			// イベント画像0
	int _CGevent1;																			// イベント画像1
	int _CGevent2;																			// イベント画像2
	int _CGevent3;																			// イベント画像3
	int _CGevent4;																			// イベント画像4
	int _CGevent5;																			// イベント画像5
	int _CGevent6;																			// イベント画像6
	int _CGevent7;																			// イベント画像7
	int _CGevent8;																			// イベント画像8
	int _CGevent9;																			// イベント画像9
	int _CGevent20;																			// イベント画像20
	int _CGevent21;																			// イベント画像21
	int _CGevent22;																			// イベント画像22
	int _CGevent23;																			// イベント画像23

	// 画面シェイク状態
	int   _shakeTimer;																		// 残りフレーム
	float _shakeAmp;																		// 振幅
	float _shakeDecay;																		// 減衰率
	float _shake_offset_x;																	// フレームのX軸オフセット
	float _shake_offset_y;																	// フレームのY軸オフセット

	VECTOR _playerStartPos;																	// プレイヤー初期位置を保存
	int _playerStartArrow;																	// プレイヤー初期の向きを保存
	int _playerStartHP;																		// プレイヤーの初期HPを保存

	int _deathfedeTimer;																	// 死亡時のフェードアウトカウント
	int _deathfadedureation;																// 死亡時のフェードアウト時間
	int _deathWaitDuration;																	// 死亡時のフェードアウト完了待ち時間
	DeathFadeState _deathFadeState;															// 死亡時のフェード状態

	bool _goalActive;																		// ゴールが有効か
	bool _goalFadeRequested;																// ゴール時のフェードが要求されたか
	int  _goalFadeTargetStage;																// ゴール時のフェード後のステージ番号


	bool _flash_active;																		// フラッシュするかどうか
	int  _flash_timer;																		// フラッシュ用タイマー
	int  _flash_interval;																	// フラッシュの間隔フレーム数
	int  _flash_duration;																	// フラッシュの合計時間
	bool _flash_visible;																	// フラッシュを表示するかどうか
	bool _fading_out_requested;																// フェードアウトが要求されたかどうか
	int  _flash_alpha_max;																	// フラッシュの最大アルファ値

	float _enemy_offset_x;																	// エネミーのオフセットX座標
	float _enemy_offset_y;																	// エネミーのオフセットY座標
	float _goal_offset_x;																	// ゴールのオフセットX座標
	float _goal_offset_y;																	// ゴールのオフセットY座標
	float _pad_offset_x;																	// 発射台のオフセットX座標
	float _pad_offset_y;																	// 発射台のオフセットY座標

	bool _title_fade_requested;																// タイトルへフェードが要求されたかどうか

	MapData*						_mapData;												// マップデータクラスのポインタ
	Player*							_player;												// プレイヤーのポインタ
	Life*							_life;													// ライフクラスのポインタ
	Goal*							_goal;													// ゴールクラスのポインタ
	Effect*							_effect;												// エフェクトクラスのポインタ
	SceneGameMenu*					_gameMenu;												// ゲームメニュークラスのポインタ
	Camera							_cam;													// カメラクラス
	std::vector<Dasheffect*>		_dasheffect;											// ダッシュエフェクトクラスのポインタ配列
	std::vector<JumpEffect*>		_jumpeffect;											// ジャンプエフェクトクラスのポインタ配列
	std::vector<DamageEffect*>		_damageeffect;											// ダメージエフェクトクラスのポインタ配列
	std::vector<LandingEffect*>		_landingeffect;											// 着地エフェクトクラスのポインタ配列
	std::vector<DashingEffect*>		_dashingeffect;											// ダッシュエフェクトクラスのポインタ配列
	std::vector<EnemySlashEffect*>	_enemySlasheffect;										// エネミースラッシュエフェクトクラスのポインタ配列
	std::vector<EnemyDeathEffect*>	_enemyDeatheffect;										// エネミーデスエフェクトクラスのポインタ配列
	std::vector<BossStrike*>		_bossstrike;											// ボスストライクエフェクトクラスのポインタ配列
	std::vector<KickEffect*>		_kickeffect;											// キックエフェクトクラスのポインタ配列
	std::vector<LifeEffect*>		_lifeeffect;											// ライフエフェクトクラスのポインタ配列
	std::vector<SitemEffect*>		_sitemeffect;											// スコアアイテムエフェクトクラスのポインタ配列
	std::vector<Bullet*>			_enemyBullet;											// エネミー弾クラスのポインタ配列
	std::vector<BossBullet*>		_bossBullet;											// ボス弾クラスのポインタ配列
	std::vector<Enemy2*>			_enemy2;												// エネミー2クラスのポインタ配列
	std::vector<Enemy*>				_enemy;													// エネミークラスのポインタ配列
	std::vector<Enemy1NoMove*>		_enemy1NoMove;											// エネミー1動かないクラスのポインタ配列
	std::vector<Item*>				_item;													// アイテムクラスへのポインタ配列
	std::vector<LaunchPad*>			_launchPad;												// 発射台クラスのポインタ配列
	std::vector<Dfloor*>			_dfloor;												// ダメージ床クラスのポインタ配列
	std::vector<CheckPoint*>		_checkPoint;											// チェックポイントクラスのポインタ配列
	std::vector<Sitem*>				_Sitem;													// スコアアイテムクラスのポインタ配列
	std::vector<Boss1*>				_boss1;													// ボスクラス1のポインタ配列
	std::vector<Boss2*>				_boss2;													// ボスクラス2のポインタ配列
	std::vector<Boss3*>				_boss3;													// ボスクラス3のポインタ配列

	SoundItemVoice* _voice1;																// ボイス1
	SoundItemVoice* _voice2;																// ボイス2
	SoundItemVoice* _voice3;																// ボイス3
	SoundItemVoice* _voice4;																// ボイス4
	SoundItemVoice* _voice5;																// ボイス5
	SoundItemVoice* _voice6;																// ボイス6
	SoundItemVoice* _voice7;																// ボイス7
	SoundItemVoice* _voice8;																// ボイス8
	SoundItemVoice* _voice9;																// ボイス9
	SoundItemSE*	_sitemse;																// スコアアイテムの効果音
	SoundItemSE*	_checkpointse;															// チェックポイントの効果音
	SoundItemSE*	_deathse;																// 死亡SE
	SoundItemSE*	_event20se;																// case20用のSE
	SoundItemOneShot* _voicedeath;															// 死亡ボイス
	SoundItemOneShot* _voicedamage;															// ダメージボイス

	// チップ消去遅延処理用構造体と配列
	struct DelayedChipErase
	{
		int x;																				// チップのX座標
		int y;																				// チップのY座標
		int timer;																			// 遅延タイマー
		int origChipNo;																		// 元のチップ番号を保存
	};
	std::vector<DelayedChipErase> _delayedChipErase;										// チップ消去遅延処理用配列

	// 最寄りの敵 
	EnemyBase* nearestEnemy = nullptr;
};

