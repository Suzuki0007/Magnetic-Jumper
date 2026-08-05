#include "DxLib.h"
#include "winmain.h"
#include "gamemain.h"
#include "mymath.h"
#include "player.h"
#include "enemy.h"
#include "mydraw.h"
#include "life.h"
#include "mp.h"
#include "goal.h"
#include "enemy2.h"
#include "enemy1nomove.h"
#include "boss1.h"
#include "boss2.h"
#include "boss3.h"
#include "scenegamemain.h"
#include "scenegamemenu.h"
#include "scenegametitle.h"
#include "scenegamestageclear.h"
#include "scenegameendingscenario.h"
#include "motiondata.h"
#include "item.h"
#include "dfloor.h"
#include "framedata.h"
#include <cmath>

// コンストラクタ
SceneGameMain::SceneGameMain(int stageNo) : _stageno(stageNo)
{
	// 難易度
	if(gGlobal)                                                                                            // global が存在する場合
    {                                                                                                       
        _easymode = gGlobal->IsEasyMode();                                                                  // イージーモードを取得
    }                                                                                                       
	else                                                                                                    // global が存在しなかったら
    {                                                                                                       
		_easymode = false;                                                                                  // イージーモードオフ
    }                                                                                                       
                                                                                                            
	_event_flag = false;                                                                                    // イベントフラグの初期化
	_event_cnt_max = 300;                                                                                   // イベントの最大カウント
	_event_cnt = 0;                                                                                         // イベントカウントの初期化
	_event_box_id = -1;                                                                                     // 現在のイベントボックスIDの初期化
    _bg_sky_size_w = 3840;                                                                                  // 1ステージ目の背景幅
    _bg_sky_size_h = 14592;                                                                                 // 1ステージ目の背景高さ
	_bgSize_w = 1920;                                                                                       // 3ステージの背景幅
    _bgSize_h = 3060;                                                                                       // 3ステージの背景高さ
	_moveY = 300;                                                                                           // プレイヤーカメラのY軸移動量
	_damageCnt = 0;                                                                                         // ダメージを受けた後の無敵時間カウント
                                                                                                            
    // 画面シェイク初期化                                                                                    
	_shakeTimer = 0;                                                                                        // ヒットストップ時間(画面を揺らす)
	_shakeAmp = 0.0f;                                                                                       // ヒットストップ振幅
	_shakeDecay = 0.85f;                                                                                    // ヒットストップ減衰率
	_shake_offset_x = 0.0f;                                                                                 // ヒットストップのX軸
	_shake_offset_y = 0.0f;                                                                                 // ヒットストップのY軸
                                                                                                            
	_startInputDelay = 0;                                                                                   // スタート時の遅延カウント
                                                                                                            
	_hitStopCnt = 0;                                                                                        // ヒットストップカウント(敵に攻撃を当てたときの一瞬停止)
                                                                                                            
	_menuX = 1720;                                                                                          //メニューX座標
	_menuY = 1015;                                                                                          //メニューY座標
                                                                                                            
	_soundplay = false;                                                                                     // 音を再生しない
                                                                                                            
	_voice1 = nullptr;                                                                                      // ボイス1の初期化
	_voice2 = nullptr;                                                                                      // ボイス2の初期化
	_voice3 = nullptr;                                                                                      // ボイス3の初期化
	_voice4 = nullptr;                                                                                      // ボイス4の初期化
	_voice5 = nullptr;                                                                                      // ボイス5の初期化
	_voice6 = nullptr;                                                                                      // ボイス6の初期化
	_voice7 = nullptr;                                                                                      // ボイス7の初期化
	_voice8 = nullptr;                                                                                      // ボイス8の初期化
	_voice9 = nullptr;                                                                                      // ボイス9の初期化
                                                                                                            
	_JumpIcon = -1;                                                                                         // ジャンプアイコン画像の初期化
	_cgstageBg = -1;                                                                                        // ステージ開始背景画像の初期化
	_checkpointse = nullptr;                                                                                // チェックポイントSEの初期化
	_deathFadeState = DeathFadeState::DEATH_FADE_NONE;                                                      // 死亡時フェード状態の初期化
	_deathWaitDuration = 0;                                                                                 // 死亡時待機時間の初期化
	_deathfadedureation = 0;                                                                                // 死亡時フェード時間の初期化
	_deathfedeTimer = 0;																                    // 死亡時フェードタイマーの初期化
	_deathse = nullptr;                                                                                     // 死亡SEの初期化
	_gamePause = 0;                                                                                         // 一時停止フラグの初期化
                                                                                                            
	_playerStartArrow = 0;                                                                                  // プレイヤー開始向きの初期化
	_playerStartPos = VGet(0.0f, 0.0f, 0.0f);                                                               // プレイヤー開始位置の初期化
	_playerStartHP = 0;                                                                                     // プレイヤー開始HPの初期化
                                                                                                            
	_sitemse = nullptr;                                                                                     // アイテム取得SEの初期化
	_start = Staging::STAGE_NONE;                                                                           // ステージ開始状態の初期化
                                                                                                            
	_voicedamage = nullptr;                                                                                 // ダメージボイスの初期化
	_voicedeath = nullptr;                                                                                  // 死亡ボイスの初期化
                                                                                                            
	_startTimer = 0;                                                                                        // ステージ開始の時間初期化
                                                                                                            
	_flash_active = false;                                                                                  // フラッシュエフェクトの有効無効
	_flash_timer = 0;                                                                                       // フラッシュエフェクトのタイマー
	_flash_interval = 4;																	                // フラッシュエフェクトの間隔
	_flash_duration = 30;																	                // フラッシュエフェクトの持続時間
	_flash_visible = false;                                                                                 // フラッシュエフェクトの表示状態
	_fading_out_requested = false;                                                                          // フェードアウトの要求フラグ
	_flash_alpha_max = 200;                                                                                 // フラッシュエフェクトの最大アルファ値

    _goalActive = (_stageno != 3);                                                                          // ゴールの有効かどうか設定（ステージ3では無効）
    _goalFadeRequested = false;                                                                             // ゴール後フェードアウトするかどうか
	_goalFadeTargetStage = 0;																		        // ゴール後フェードアウト先のステージ番号

	_cgstageBg = LoadGraph("res/MisshioStart.png");                                                         // ステージ開始背景画像の読み込み
    _start = Staging::STAGE_START;                                                                          // ゲームを始めるかどうか
	_gamePause = 1;                                                                                         // ゲーム一時停止状態にする
	_deathfedeTimer = 0;                                                                                    // 死亡時のフェードアウトカウント
	_deathfadedureation = 30;																		        // 死亡時のフェードアウト時間
	_deathWaitDuration = 40;                                                                                //  死亡時のフェードアウト完了待ち時間
	_deathFadeState = DeathFadeState::DEATH_FADE_NONE;                                                      // 死亡時のフェード状態
                                                            
	_enemy_offset_x = 0.0f;                                                                                 // エネミーのオフセットX座標初期化
	_enemy_offset_y = 0.0f;                                                                                 // エネミーのオフセットY座標初期化
	_goal_offset_x = 0.0f;                                                                                  // ゴールのオフセットX座標初期化
	_goal_offset_y = 0.0f;                                                                                  // ゴールのオフセットY座標初期化
	_pad_offset_x = 0.0f;                                                                                   // 発射台のオフセットX座標初期化
	_pad_offset_y = 0.0f;                                                                                   // 発射台のオフセットY座標初期化

	_title_fade_requested = false;                                                                          // タイトルへフェードアウトが要求されたかどうか

	// プレイヤーの画像初期化                                                                              
    for (int i = 0; i < _PT_PLAYER_ALLNUM_; ++i)                                                            
    {                                                                                                       
		_cgChara[i] = -1;                                                                                   // プレイヤー画像の初期化
    }                                                                                                       
                                                                                                            
	// 背景画像の初期化                                                                                     
    for(int j = 0; j < BG_NUM1; ++j)                                                                        
    {                                                                                                       
		_cgBg1[j] = -1;                                                                                     // ステージ1背景画像の初期化
    }                                                                                                       
                                                                                                            
	_cgBg2 = -1;                                                                                            // ステージ2背景画像の初期化
	_cgBg3 = -1;   																			                // ステージ3背景画像の初期化
                                                                                                            
	// ステージ3背景画像2の初期化                                                                           
    for(int k = 0; k < BG_NUM2; ++k)                                                                        
    {                                                                                                       
		_cgBg4[k] = -1;                                                                                     // ステージ3背景画像2の初期化
	}                                                                                                       
                                                                                                            
	_cgMenu = -1;                                                                                           // メニュー画像の初期化
                                                                                                            
	// ステージごとの読み込み                                                                              
    switch (stageNo)                                                                                        
    {                                                                                                       
	    case 1:                                                                                             // ステージ 1
        {                                                                                                   
			_cgBg2 = LoadGraph("res/BackGround/Bg_sky.png");                                                // ステージ1背景画像の読み込み
			_cgBg1[0] = LoadGraph("res/BackGround/Bg_cloud1.png");                                          // ステージ1背景画像の読み込み
			_cgBg1[1] = LoadGraph("res/BackGround/BG_Stage1_tower.png");                                    // ステージ1背景画像の読み込み
			_cgBg1[2] = LoadGraph("res/BackGround/Bg_cloud3.png");                                          // ステージ1背景画像の読み込み
			_cgBg1[3] = LoadGraph("res/BackGround/Bg_Cloud_F.png");                                         // ステージ1背景画像の読み込み
                                                                                                            
			_JumpIcon = LoadGraph("res/JumpIcon.png");                                                      // ジャンプアイコン画像の読み込み
                                                                                                            
			_cgMenu = LoadGraph("res/MenuIcon.png");                                                        // メニュー画像の読み込み

			_bgm          = new SoundItemBGM("res/bgm/BGM_stage1.wav", "BGM_STAGE1");                       // ステージ1BGMの読み込み
			_oneshot      = new SoundItemOneShot("res/voice/ne-su/Dead.wav", "Dead");                       // 死亡ボイスの読み込み
			_voice1       = new SoundItemVoice("res/voice/nabi/uewo.wav", "uewo");                          // ボイス1の読み込み
			_voice2       = new SoundItemVoice("res/voice/nabi/tekihakkenn.wav", "tekihakkenn");            // ボイス2の読み込み
			_voice3       = new SoundItemVoice("res/voice/nabi/taidenn.wav", "taidenn");                    // ボイス3の読み込み
			_voice4       = new SoundItemVoice("res/voice/nabi/kuzuresou.wav", "kuzuresou");                // ボイス4の読み込み
			_voice5       = new SoundItemVoice("res/voice/nabi/rennzoku.wav", "rennzoku");                  // ボイス5の読み込み
			_voice6       = new SoundItemVoice("res/voice/nabi/hassya.wav", "hassya");                      // ボイス6の読み込み
			_voice7       = new SoundItemVoice("res/voice/nabi/rakka.wav", "rakka");                        // ボイス7の読み込み
			_voice8       = new SoundItemVoice("res/voice/nabi/sasuga.wav", "sasuga");                      // ボイス8の読み込み
			_voice9       = new SoundItemVoice("res/voice/nabi/yarimasita.wav", "yarimasita");              // ボイス9の読み込み
			_deathse      = new SoundItemSE("res/se/SE_PLdead.mp3", "death");                                    // 死亡SEの読み込み
			_checkpointse = new SoundItemSE("res/se/SE_CheckPoint.mp3", "checkpoint");                      // チェックポイントSEの読み込み
			_sitemse      = new SoundItemSE("res/se/Se_sitem.wav", "sitemget");                                  // アイテム取得SEの読み込み
			_bgm->SetVolume(100);                                                                           // ステージ1BGMの音量設定
			_soundplay = false;                                                                             // 音を再生しない
			_bgm->Play();                                                                                   // ステージ1BGMの再生
            break;
        }
		case 2:                                                                                             // ステージ 2
        {
			_cgBg2 = LoadGraph("res/BackGround/BG_Stage2.png");                                             // ステージ2背景画像の読み込み

			_JumpIcon = LoadGraph("res/JumpIcon.png");                                                      // ジャンプアイコン画像の読み込み

			_cgMenu = LoadGraph("res/MenuIcon.png");                                                        // メニュー画像の読み込み

			_oneshot        = new SoundItemOneShot("res/voice/ne-su/Dead.wav", "Dead");                     // 死亡ボイスの読み込み
			_voice1         = new SoundItemVoice("res/voice/nabi/uewo.wav", "uewo");                        // ボイス1の読み込み
			_voice2         = new SoundItemVoice("res/voice/nabi/tekihakkenn.wav", "tekihakkenn");          // ボイス2の読み込み
			_voice3         = new SoundItemVoice("res/voice/nabi/taidenn.wav", "taidenn");                  // ボイス3の読み込み
			_voice4         = new SoundItemVoice("res/voice/nabi/kuzuresou.wav", "kuzuresou");              // ボイス4の読み込み
			_voice5         = new SoundItemVoice("res/voice/nabi/rennzoku.wav", "rennzoku");                // ボイス5の読み込み
			_voice6         = new SoundItemVoice("res/voice/nabi/hassya.wav", "hassya");                    // ボイス6の読み込み
			_voice7         = new SoundItemVoice("res/voice/nabi/rakka.wav", "rakka");                      // ボイス7の読み込み
			_voice8         = new SoundItemVoice("res/voice/nabi/sasuga.wav", "sasuga");                    // ボイス8の読み込み
			_voice9         = new SoundItemVoice("res/voice/nabi/yarimasita.wav", "yarimasita");            // ボイス9の読み込み
			_bgm            = new SoundItemBGM("res/bgm/BGM_stage2.wav", "BGM_STAGE2");                     // ステージ2BGMの読み込み
			_deathse        = new SoundItemSE("res/se/SE_PLdead.mp3", "death");                             // 死亡SEの読み込み
			_checkpointse   = new SoundItemSE("res/se/SE_CheckPoint.mp3", "checkpoint");                    // チェックポイントSEの読み込み
			_sitemse        = new SoundItemSE("res/se/Se_sitem.wav", "sitemget");                           // アイテム取得SEの読み込み
			_bgm->SetVolume(100);                                                                           // ステージ2BGMの音量設定
			_bgm->Play();                                                                                   // ステージ2BGMの再生
            break;
        }
		case 3:                                                                                             // ステージ 3
        {
			_cgBg3 = LoadGraph("res/BackGround/Bg_Stage3_1.png");                                           // ステージ3背景画像の読み込み
			_cgBg4[0] = LoadGraph("res/BackGround/Bg_Stage3_2.png");                                        // ステージ3背景画像2の読み込み
			_cgBg4[1] = LoadGraph("res/BackGround/Stage3_3.png");                                           // ステージ3背景画像2の読み込み
            
			_JumpIcon = LoadGraph("res/JumpIcon.png");                                                      // ジャンプアイコン画像の読み込み
            
			_cgMenu = LoadGraph("res/MenuIcon.png");                                                        // メニュー画像の読み込み
            
			_voicedeath     = new SoundItemOneShot("res/voice/boss/Boss_dead.wav", "boss_death");           // ボス死亡ボイスの読み込み
			_oneshot        = new SoundItemOneShot("res/voice/ne-su/Dead.wav", "Dead");                     // 死亡ボイスの読み込み
			_bgm            = new SoundItemBGM("res/bgm/BGM_boss.wav", "BGM_STAGE3");                       // ステージ3BGMの読み込み
			_deathse        = new SoundItemSE("res/se/SE_PLdead.mp3", "death");                             // 死亡SEの読み込み
			_checkpointse   = new SoundItemSE("res/se/SE_CheckPoint.mp3", "checkpoint");                    // チェックポイントSEの読み込み
			_sitemse        = new SoundItemSE("res/se/Se_sitem.wav", "sitemget");                           // アイテム取得SEの読み込み
            _bgm->SetVolume(100);                                                                           // ステージ3BGMの音量設定
			_bgm->Play();                                                                                   // ステージ3BGMの再生
            break;
        }
    }

	_life = new Life();                                                                                     // ライフの初期化
	_goal = new Goal();                                                                                     // ゴールの初期化
	_player = new Player(this);                                                                             // プレイヤーの初期化
	_effect = new Effect();                                                                                 // エフェクトの初期化
	_gameMenu = new SceneGameMenu();                                                                        // ゲームメニューの初期化

	_CGevent0 = LoadGraph("res/Event/uewo.png");                                                            // event0の画像読み込み
	_CGevent1 = LoadGraph("res/Event/tekihakkenn.png");                                                     // event1の画像読み込み
	_CGevent2 = LoadGraph("res/Event/taidenn.png");                                                         // event2の画像読み込み
	_CGevent3 = LoadGraph("res/Event/kuzuresou.png");                                                       // event3の画像読み込み 
	_CGevent4 = LoadGraph("res/Event/rennzoku.png");                                                        // event4の画像読み込み
	_CGevent5 = LoadGraph("res/Event/hassya.png");                                                          // event5の画像読み込み
	_CGevent6 = LoadGraph("res/Event/rakka.png");                                                           // event6の画像読み込み
	_CGevent7 = LoadGraph("res/Event/sasuga.png");                                                          // event7の画像読み込み
	_CGevent8 = LoadGraph("res/Event/yarimasita.png");  											        // event8の画像読み込み
	_CGevent9 = LoadGraph("res/T_BG.png");                                                                  // event9の画像読み込み
	_CGevent20 = LoadGraph("res/Howto_Jump.png");                                                           // event20の画像読み込み
	_CGevent21 = LoadGraph("res/Howto_dash.png");                                                           // event21の画像読み込み
	_CGevent22 = LoadGraph("res/HowtoplayAttack.png");                                                      // event22の画像読み込み
	_CGevent23 = LoadGraph("res/Howto_Charge.png");                                                         // event23の画像読み込み
    _event20se = new SoundItemSE("res/se/SE_Howtoplay.mp3", "event20se");                                   // event20のSE

	const auto path = _T("res\\04_platformerB\\");                                                          // マップデータのパス
	std::string json;                                                                                       // マップデータのjsonファイル名
	// ステージごとのjsonファイル選択
	if(_stageno == 1)                                                                                       // ステージ 1
    {
		json = "stage1v14.json";                                                                            // マップデータのjsonファイル名
    }
	else if(_stageno == 2)                                                                                  // ステージ 2
    {
		json = "stage2v14.json";                                                                            // マップデータのjsonファイル名
    }
	else if(_stageno == 3)                                                                                  // ステージ 3
    {
		json = "stage3vM2.json";                                                                            // マップデータのjsonファイル名
	}
	tiled::TiledMap* tiledMap = tiled::CreateMapData(path, json);                                           // マップデータの生成
	_mapData = new MapData();                                                                               // マップデータクラスの生成
	_mapData->SetMap(tiledMap);                                                                             // マップデータの設定
	// マップデータの読み込めていない場合は終了
	if(!_mapData->Load(path))                                                                               // 読み込み失敗時 
    {
		delete _mapData;                                                                                    // マップデータ解放
		_mapData = nullptr;                                                                                 // マップデータ無効化
        return;                                                                                             // 失敗時は以降を実行しない
    }

	const int tileSize = _mapData->GetTileSize();                                                           // タイルサイズを取得

	_enemy_offset_x = 0.0f;                                                                                 // エネミーのオフセットX軸
	_enemy_offset_y = 0.0f;                                                                                 // エネミーのオフセットY軸
	_goal_offset_x = 0.0f;                                                                                  // ゴールのオフセットX軸
	_goal_offset_y = -86.0f;                                                                                // ゴールのオフセットY軸
	_pad_offset_x = -34.0f;                                                                                 // 発射台のオフセットX軸
	_pad_offset_y = -128.0f;                                                                                // 発射台のオフセットY軸

	// ゴールを足元中心に変換
    auto ToBaseGoal = [&](float ox, float oy) -> VECTOR
    {
        return VGet
        (
			ox + tileSize * 0.5f + _goal_offset_x,                                                          // X軸の中心
			oy + tileSize + _goal_offset_y,                                                                 // Y軸の足元
			0.0f                                                                                            // Z軸
        );                                                                                       
    };
	// 発射台を足元中心に変換
    auto ToBasePad = [&](float ox, float oy) -> VECTOR
    {
        return VGet
        (
			ox + tileSize * 0.5f + _pad_offset_x,                                                           // X軸の中心
			oy + tileSize + _pad_offset_y,                                                                  // Y軸の足元
			0.0f                                                                                            // Z軸
        );
    };
	// エネミーを足元中心に変換
    auto ToBase = [&](float ox, float oy) -> VECTOR
    {
        return VGet(
            ox + tileSize * 0.5f + _enemy_offset_x,                                                         // X軸の中心
            oy + tileSize + _enemy_offset_y,                                                                // Y軸の足元
			0.0f                                                                                            // Z軸
        );
    };

    // チップアニメーション
    _mapData->RegisterExternalChipAnimation
    (
		3,                                                                                                  // ダメージ床
        "res/animation/F_Damage2.png",                                                                      // 画像読み込み
		60,                                                                                                 // 分割して得る合計画像数
		60, 1,                                                                                              // スプライトシートの分割数(x,y)
		96, 96,                                                                                             // 幅, 高さ
		2                                                                                                   // フレーム切替の速さ
    );
    _mapData->RegisterExternalChipAnimation
    (
		49,                                                                                                 // ダメージ床
		"res/animation/Dfloorx2.png",                                                                       // 画像読み込み
		60,                                                                                                 // 分割して得る合計画像数
		60, 1,                                                                                              // スプライトシートの分割数(x,y)
		96, 96,                                                                                             // 幅, 高さ
		2                                                                                                   // フレーム切替の速さ
    );

	// JSONからオブジェクトを読み込む
	for(auto& obj : tiledMap->objects)                                                                      // オブジェクトのループ
    {
		// プレイヤーの生成
		if(obj.className == "player")                                                                       // プレイヤー
        {
			_player->SetPos(VGet(static_cast<float>(obj.x), static_cast<float>(obj.y), 0.0f));              // プレイヤー位置設定
			_player->SetArrow(obj.arrow);                                                                   // プレイヤー向き設定
			_player->ResetLandingFlag();                                                                    // 着地フラグリセット

			_playerStartPos = VGet(static_cast<float>(obj.x), static_cast<float>(obj.y), 0.0f);             // プレイヤー開始位置設定(チェックポイント用)
			_playerStartArrow = obj.arrow;                                                                  // プレイヤー開始向き設定(チェックポイント用)
			_playerStartHP = _player->GetHP();                                                              // プレイヤー開始HP設定(チェックポイント用)
        }
		// 敵1の生成
		if(obj.className == "enemy")                                                                        // 敵1
        {
			Enemy* enemyInstance = new Enemy(this);                                                         // 敵1生成
			enemyInstance->SetPos(ToBase(static_cast<float>(obj.x), static_cast<float>(obj.y)));            // 敵1位置設定
			enemyInstance->SetArrow(obj.arrow);                                                             // 敵1向き設定
			_enemy.push_back(enemyInstance);                                                                // 敵1リストに追加
        }
		// 敵2の生成
		if(obj.className == "enemy2")                                                                       // 敵2
        {
			Enemy2* itemInstance = new Enemy2(this);                                                        // 敵2生成
			itemInstance->SetPos(ToBase(static_cast<float>(obj.x), static_cast<float>(obj.y)));             // 敵2位置設定
			itemInstance->SetArrow(obj.arrow);                                                              // 敵2向き設定
			_enemy2.push_back(itemInstance);                                                                // 敵2リストに追加
		}
		// 敵3の生成
        if(obj.className == "enemy3")                                                                       // 敵3
        {
			Enemy1NoMove* enemy1nomoveInstance = new Enemy1NoMove(this);                                    // 敵3生成
			enemy1nomoveInstance->SetPos(ToBase(static_cast<float>(obj.x), static_cast<float>(obj.y)));     // 敵3位置設定
			enemy1nomoveInstance->SetArrow(obj.arrow);                                                      // 敵3向き設定    
			_enemy1NoMove.push_back(enemy1nomoveInstance);                                                  // 敵3リストに追加
		}
		// ボス1の生成
		if(obj.className == "boss1")                                                                        // ボス1
        {
			Boss1* boss1Instance = new Boss1(this);                                                         // ボス1生成
			boss1Instance->SetPos(ToBase(static_cast<float>(obj.x), static_cast<float>(obj.y)));            // ボス1位置設定
			boss1Instance->SetArrow(obj.arrow);                                                             // ボス1向き設定
			_boss1.push_back(boss1Instance);                                                                // ボス1リストに追加
        }
		// ボス2の生成
		if(obj.className == "boss2")                                                                        // ボス2
        {
			Boss2* boss2Instance = new Boss2(this);                                                         // ボス2生成
			boss2Instance->SetPos(ToBase(static_cast<float>(obj.x), static_cast<float>(obj.y)));            // ボス2位置設定
			boss2Instance->SetArrow(obj.arrow);                                                             // ボス2向き設定
			_boss2.push_back(boss2Instance);          													    // ボス2リストに追加
		}
		// ボス3の生成
		if(obj.className == "boss3")                                                                        // ボス3
        {
			Boss3* boss3Instance = new Boss3(this);                                                         // ボス3生成
			boss3Instance->SetPos(ToBase(static_cast<float>(obj.x), static_cast<float>(obj.y)));            // ボス3位置設定
			boss3Instance->SetArrow(obj.arrow);                                                             // ボス3向き設定
			boss3Instance->SetSearchRadius(10000);                                                          // ボス3の索敵範囲を設定する
			_boss3.push_back(boss3Instance);                                                                // ボス3リストに追加
        }
		// ゴールの生成
		if(obj.className == "goal")                                                                         // ゴール
        {
			_goal->SetPos(ToBaseGoal(static_cast<float>(obj.x), static_cast<float>(obj.y)));                // ゴール位置設定
        }
		// 発射台の生成
		if(obj.className == "lpad")                                                                         // 発射台
        {
			LaunchPad* launchPadInstance = new LaunchPad();                                                 // 発射台生成
			launchPadInstance->SetPos(ToBasePad(static_cast<float>(obj.x), static_cast<float>(obj.y)));     // 発射台位置設定
			launchPadInstance->SetArrow(obj.arrow);                                                         // 発射台向き設定
			_launchPad.push_back(launchPadInstance);                                                        // 発射台リストに追加
        }
		// ダメージ床の生成
		if(obj.className == "dfloor")                                                                       // ダメージ床
        {
			Dfloor* dfloorInstance = new Dfloor();                                                          // ダメージ床生成
			dfloorInstance->SetPos(VGet(static_cast<float>(obj.x), static_cast<float>(obj.y), 0.0f));       // ダメージ床位置設定
			_dfloor.push_back(dfloorInstance);                                                              // ダメージ床リストに追加
        }
		// ライフアイテムの生成
		if(obj.className == "item")                                                                         // ライフアイテム
        {
			Item* itemInstance = new Item(this);                                                            // ライフアイテム生成
			itemInstance->SetPos(VGet(static_cast<float>(obj.x), static_cast<float>(obj.y), 0.0f));         // ライフアイテム位置設定
			_item.push_back(itemInstance);                                                                  // ライフアイテムリストに追加
        }
		// スコアアイテムの生成
		if(obj.className == "Sitem")                                                                        // スコアアイテム
        {
			Sitem* SitemInstance = new Sitem();                                                             // スコアアイテム生成
			SitemInstance->SetPos(VGet(static_cast<float>(obj.x), static_cast<float>(obj.y), 0.0f));        // スコアアイテム位置設定
			_Sitem.push_back(SitemInstance);                                                                // スコアアイテムリストに追加
        }
		// チェックポイントの生成
		if(obj.className == "checkpoint")                                                                   // チェックポイント
        {
			CheckPoint* CheckPointInstance = new CheckPoint();                                              // チェックポイント生成
			CheckPointInstance->SetPos(VGet(static_cast<float>(obj.x), static_cast<float>(obj.y), 0.0f));   // チェックポイント位置設定
			_checkPoint.push_back(CheckPointInstance);                                                      // チェックポイントリストに追加
        }
    }

	_cam._rcLimit.x = 0;                                                                                    // X軸のカメラリミット設定
	_cam._rcLimit.y = 0;                                                                                    // Y軸のカメラリミット設定
	_cam._rcLimit.w = _mapData->GetWorldSizeW();                                                            // 幅のカメラリミット設定
	_cam._rcLimit.h = _mapData->GetWorldSizeH();                                                            // 高さのカメラリミット設定
                                                                                   
	ColorFadeIn(20);                                                                                        // フェードイン開始
}

// デストラクタ
SceneGameMain::~SceneGameMain() 
{
	delete _mapData;                                                                                        // マップデータの解放
	delete _life;                                                                                           // ライフの解放
	delete _goal;                                                                                           // ゴールの解放
	delete _player;                                                                                         // プレイヤーの解放
	delete _effect;                                                                                         // エフェクトの解放
	delete _gameMenu;                                                                                       // ゲームメニューの解放
	delete _checkpointse;                                                                                   // チェックポイントSEの解放
	delete _sitemse;                                                                                        // アイテム取得SEの解放
	delete _deathse;                                                                                        // 死亡SEの解放
	delete _voicedamage;                                                                                    // ダメージボイスの解放

	// 敵1の解放
    for (auto& enemy1 : _enemy)
    {
		delete enemy1;                                                                                      // 敵1解放
	}
	_enemy.clear();                                                                                         // 敵1リストクリア

	// 敵2の解放
    for (auto& enemy2 : _enemy2)
    {
		delete enemy2;                                                                                      // 敵2解放
	}
	_enemy2.clear();                                                                                        // 敵2リストクリア

	// 敵弾の解放
    for (auto& bullet : _enemyBullet)
    {
		delete bullet;                                                                                      // 敵弾解放
    }
	_enemyBullet.clear();                                                                                   // 敵弾リストクリア

	// ボス1の解放
    for (auto& boss1 : _boss1)
    {
		delete boss1;                                                                                       // ボス1解放
    }
	_boss1.clear();                                                                                         // ボス1リストクリア

	// ボス2の解放
    for (auto& Boss2 : _boss2)
    {
		delete Boss2;                                                                                       // ボス2解放
    }
	_boss2.clear();                                                                                         // ボス2リストクリア

	// ボス3の解放
    for (auto& Boss3 : _boss3)
    {
		delete Boss3;                                                                                       // ボス3解放
	}
	_boss3.clear(); 																				        // ボス3リストクリア

	// ボス弾の解放
    for (auto& bossbullet : _bossBullet)
    {
		delete bossbullet;                                                                                  // ボス弾解放
	}
	_bossBullet.clear();                                                                                    // ボス弾リストクリア

	// 敵3の解放
    for(auto & enemy1nomove : _enemy1NoMove)
    {
		delete enemy1nomove;                                                                                // 敵3解放
	}
	_enemy1NoMove.clear();                                                                                  // 敵3リストクリア    

	// 歩きエフェクトの解放
    for (auto& dasheffect : _dasheffect)
    {
		delete dasheffect;                                                                                  // ダッシュエフェクト解放
    }
	_dasheffect.clear();                                                                                    // ダッシュエフェクトリストクリア

	// ジャンプエフェクトの解放
    for (auto& jumpeffect : _jumpeffect)
    {
		delete jumpeffect;                                                                                  // ジャンプエフェクト解放
	}
	_jumpeffect.clear();                                                                                    // ジャンプエフェクトリストクリア

	// ダメージエフェクトの解放
    for (auto& damageeffect : _damageeffect)
    {
		delete damageeffect;                                                                                // ダメージエフェクト解放
	}
	_damageeffect.clear();                                                                                  // ダメージエフェクトリストクリア

	// 着地エフェクトの解放
    for (auto& landingeffect : _landingeffect)
    {
		delete landingeffect;                                                                               // 着地エフェクト解放
    }
	_landingeffect.clear();                                                                                 // 着地エフェクトリストクリア

	// ダッシュエフェクトの解放
    for(auto& dashingeffect : _dashingeffect)
    {
		delete dashingeffect;                                                                               // ダッシュエフェクト解放
	}
	_dashingeffect.clear();                                                                                 // ダッシュエフェクトリストクリア

	// 敵スラッシュエフェクトの解放
    for(auto& enemySlasheffect : _enemySlasheffect)
    {
		delete enemySlasheffect;                                                                            // 敵スラッシュエフェクト解放
    }
	_enemySlasheffect.clear();     																		    // 敵スラッシュエフェクトリストクリア

	// ボスストライクエフェクトの解放
    for (auto& bossstrike : _bossstrike)
    {
		delete bossstrike;                                                                                  // ボスストライクエフェクト解放
    }
	_bossstrike.clear();                                                                                    // ボスストライクエフェクトリストクリア

	// キックエフェクトの解放
    for(auto& kickeffect: _kickeffect)
    {
		delete kickeffect;                                                                                  // キックエフェクト解放
	}
	_kickeffect.clear();                                                                                    // キックエフェクトリストクリア
    
	// ライフエフェクトの解放
    for(auto& lifeeffect : _lifeeffect)
    {
		delete lifeeffect;                                                                                  // ライフエフェクト解放
    }
	_lifeeffect.clear();                                                                                    // ライフエフェクトリストクリア

	// スコアエフェクトの解放
    for(auto& SitemEffect : _sitemeffect)
    {
		delete SitemEffect;                                                                                 // スコアエフェクト解放
    }
	_sitemeffect.clear();    																			    // スコアエフェクトリストクリア

	// ライフアイテムの解放
    for(auto& item : _item)
    {
		delete item;                                                                                        // ライフアイテム解放
	}
	_item.clear();                                                                                          // ライフアイテムリストクリア

	// ダメージ床の解放
    for (auto& dfloor : _dfloor)
    {
		delete dfloor;                                                                                      // ダメージ床解放
    }
	_dfloor.clear();                                                                                        // ダメージ床リストクリア

	// 発射台の解放
    for(auto& launchPad : _launchPad)
    {
		delete launchPad;                                                                                   // 発射台解放
    }
	_launchPad.clear();                                                                                     // 発射台リストクリア

	// スコアアイテムの解放
    for(auto& Sitem : _Sitem)
    {
		delete Sitem;                                                                                       // スコアアイテム解放
    }
	_Sitem.clear();                                                                                         // スコアアイテムリストクリア

	// チェックポイントの解放
    for(auto& CheckPoint : _checkPoint)
    {
		delete CheckPoint;                                                                                  // チェックポイント解放
	}
	_checkPoint.clear();                                                                                    // チェックポイントリストクリア

	// 1ステージ目の背景画像の解放
    for(int i = 0; i < BG_NUM1; i++)
    {
		// 背景画像が存在する場合
		if(_cgBg1[i] != -1)                                                                                 // 背景画像が存在する場合
        {
			DeleteGraph(_cgBg1[i]);                                                                         // 背景画像の解放
        }
    }
	DeleteGraph(_cgBg2);                                                                                    // 2ステージ目の背景画像の解放
	DeleteGraph(_cgBg3);                                                                                    // 3ステージ目の背景画像の解放

	// プレイヤー画像の解放
    for (int i = 0; i < _PT_PLAYER_ALLNUM_; i++)
    {
		// プレイヤー画像が存在する場合
		if(_cgChara[i] != -1)                                                                               // プレイヤー画像が存在したら
        {
			DeleteGraph(_cgChara[i]);                                                                       // プレイヤー画像の解放
        }
    }

	DeleteGraph(_JumpIcon);                                                                                 // ジャンプアイコン画像の解放
	DeleteGraph(_cgMenu);                                                                                   // メニュー画像の解放

	// 3ステージ目の背景画像2の解放
    for(int j = 0; j < BG_NUM2; j++)
    {
		// 背景画像が存在する場合
		if(_cgBg4[j] != -1)                                                                                 // 背景画像が存在したら
        {
			DeleteGraph(_cgBg4[j]);                                                                         // 背景画像の解放
        }
	}

	DeleteGraph(_CGevent0);                                                                                 // event0の画像解放
	DeleteGraph(_CGevent1);                                                                                 // event1の画像解放
	DeleteGraph(_CGevent2);                                                                                 // event2の画像解放
	DeleteGraph(_CGevent3);                                                                                 // event3の画像解放
	DeleteGraph(_CGevent4);                                                                                 // event4の画像解放
	DeleteGraph(_CGevent5);                                                                                 // event5の画像解放
	DeleteGraph(_CGevent6);                                                                                 // event6の画像解放
	DeleteGraph(_CGevent7);                                                                                 // event7の画像解放
	DeleteGraph(_CGevent8);                                                                                 // event8の画像解放
	DeleteGraph(_CGevent9);                                                                                 // event9の画像解放
	DeleteGraph(_CGevent20);                                                                                // event20の画像解放
	DeleteGraph(_CGevent21);                                                                                // event21の画像解放
	DeleteGraph(_CGevent22);                                                                                // event22の画像解放
	DeleteGraph(_CGevent23);                                                                                // event23の画像解放
    
	DeleteGraph(_cgstageBg);                                                                                // ステージ背景画像の解放

	// ボイス1の停止
	if(_voice1)					                                                                            // ボイス1が存在する場合
    {
		_voice1->Stop();	                                                                                // ボイス1を停止
    }
	// ボイス2の停止
	if(_voice2)					                                                                            // ボイス2が存在する場合
    {
		_voice2->Stop();			                                                                        // ボイス2を停止
    }
	// ボイス3の停止
	if(_voice3)					                                                                            // ボイス3が存在する場合
    {
		_voice3->Stop();			                                                                        // ボイス3を停止
    }
	// ボイス4の停止
	if(_voice4)					                                                                            // ボイス4が存在する場合
    {
		_voice4->Stop();		                                                                            // ボイス4を停止
    }
	// ボイス5の停止
	if(_voice5)					                                                                            // ボイス5が存在する場合
    {
		_voice5->Stop();			                                                                        // ボイス5を停止
    }
	// ボイス6の停止
	if(_voice6)					                                                                            // ボイス6が存在する場合
    {
		_voice6->Stop();		                                                                        	// ボイス6を停止
    }
	// ボイス7の停止
	if(_voice7)				                                                                            	// ボイス7が存在する場合
    {
		_voice7->Stop();			                                                                        // ボイス7を停止
    }
	// ボイス8の停止
	if(_voice8)				                                                                                // ボイス8が存在する場合
    {
		_voice8->Stop();			                                                                        // ボイス8を停止
    }
	// ボイス9の停止
	if(_voice9)					                                                                            // ボイス9が存在する場合
    {
		_voice9->Stop();			                                                                        // ボイス9を停止
    }
	// ボイス死亡の停止
	if(_voicedeath)                                                                                         // ボイス死亡が存在する場合
    {
		_voicedeath->Stop();                                                                                // ボイス死亡を停止
    }
	// event20のSE解放
	if(_event20se)                                                                                          // event20のSEが存在する場合
    {
		delete _event20se;                                                                                  // event20のSE解放
		_event20se = nullptr;                                                                               // event20のSE無効化
    }
}

// 入力処理
void SceneGameMain::Input()
{
    _gameMenu->Input();                                                                                     // メニューの入力処理

    // ゲームメニュー表示中は以降の入力処理を行わない
    if(_gameMenu->IsGameMenu())                                                                             // ゲームメニュー表示中なら
    {
        return;                                                                                             // 以降の入力処理を行わない
    }

    // PAD_INPUT_3 でステージクリア処理
    if(gPad._trg & PAD_INPUT_7)
    {
        // 既にフェード要求中や一時停止中なら無視
        if(_goalFadeRequested || _gamePause != 0)                                                           // フェード要求中または一時停止中
        {
            return;                                                                                         // 以降の入力処理を行わない
        }

		// ステージ3以外かつゴールが出ていない場合は無視
        if(_stageno != 3 && !_goalActive)                                                                   // ステージ3以外かつゴールが出ていない場合
        {
            return;                                                                                         // 以降の入力処理を行わない
        }

        // フェード開始してシーン切り替え
        _goalFadeRequested = true;                                                                          // フェード要求をセット
        _goalFadeTargetStage = _stageno;                                                                    // フェード後のステージを設定
        _gamePause = 1;                                                                                     // 一時停止状態に設定
        // BGM停止
        if(_bgm)                                                                                            // BGMが存在する場合
        {
            _bgm->Stop();                                                                                   // BGM停止
        }
        ColorFadeOut(0, 0, 0, 30);                                                                          // 黒でフェードアウト開始
    }
}

// カメラシェイク開始
void SceneGameMain::StartCameraShake(int duration, float amplitude)
{
	_shakeTimer = duration;     // シェイク継続時間をセット
	_shakeAmp = amplitude;      // シェイク振幅をセット
}

// カメラシェイク更新
void SceneGameMain::UpdateCameraShake()
{
	// シェイク中か？
	if(_shakeTimer > 0)                                         // シェイク中なら
    {
		_shakeTimer--;                                          // タイマーを減らす

		float rx = (GetRand(2000) - 1000) / 1000.0f;            // -1.0f ～ +1.0f のランダム値
		float ry = (GetRand(2000) - 1000) / 1000.0f;            // -1.0f ～ +1.0f のランダム値

		_shake_offset_x = rx * _shakeAmp;                       // シェイクのX軸オフセット計算
		_shake_offset_y = ry * _shakeAmp;                       // シェイクのY軸オフセット計算

		_shakeAmp *= _shakeDecay;                               // シェイク振幅を減衰させる

		// シェイク終了判定
		if(_shakeTimer <= 0 || _shakeAmp < 0.1f)                // シェイク終了判定
        {
			_shakeTimer = 0;                                    // タイマーを0にセット
			_shake_offset_x = 0.0f;                             // シェイクのX軸オフセットを0にセット
			_shake_offset_y = 0.0f;                             // シェイクのY軸オフセットを0にセット
        }
    }
	else                                                        // シェイクしていない場合
    {
		_shake_offset_x = 0.0f;                                 // シェイクのX軸オフセットを0にセット
		_shake_offset_y = 0.0f;                                 // シェイクのY軸オフセットを0にセット
    }
}

// setcursorがロックオン画像の表示
// IsValidTargetはターゲットが有効かどうか(もし範囲外でたら解除する)
// nearestEnemyは一番近い敵を指すポインタ,同じ方向に敵二体いたら近い方を指す
// trycandiate 敵を
// HasLineOfSight　敵とプレイヤーの間に壁があると引力キックできないようにする
//↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓
void SceneGameMain::MagnetAttack()
{
    int px = static_cast<int>(_player->GetX());           //playerのx位置情報
    int py = static_cast<int>(_player->GetY());           //playerのy位置情報

    // 指定ターゲットのみONにし、他はOFF
    auto SetCursorFor = [&](EnemyBase* target)
        {                                                                                          // 敵配列のカーソル状態を設定（ターゲットだけON）
            for(auto& e : _enemy) { if(e)  e->SetisCursor(e == target); }                          // 敵2配列のカーソル状態を設定
            for(auto& e2 : _enemy2) { if(e2) e2->SetisCursor(e2 == target); }                      // 固定敵配列のカーソル状態を設定
            for(auto& e1nm : _enemy1NoMove) { if(e1nm) { e1nm->SetisCursor(e1nm == target); } }    // Boss1配列のカーソル状態を設定
            for(auto& b1 : _boss1) { if(b1) b1->SetisCursor(b1 == target); }                       // Boss2配列のカーソル状態を設定
            for(auto& b2 : _boss2) { if(b2) b2->SetisCursor(b2 == target); }                       // Boss3配列のカーソル状態を設定
            for(auto& b3 : _boss3) { if(b3) b3->SetisCursor(b3 == target); }                       // ラムダ終了（指定ターゲット以外をOFFにするユーティリティ）
        };

    auto HasLineOfSight = [&](float sx, float sy, float tx, float ty)->bool
        {
            // 変更点: 引力攻撃中は視界チェックを無効化して常に true を返す
            if(_player && _player->GetIsMagnet())
            {
                return true;
            }

            if(!_mapData) return true;                                               // 敵とプレイヤーの間に障害物あるかどうか
            float dx = tx - sx;                                                      // 始点->終点のX差分
            float dy = ty - sy;                                                      // 始点->終点のY差分
            float dist = std::sqrt(dx * dx + dy * dy);                               // 距離を計算
            if(dist < 0.0001f) return true;                                          // ほぼ同位置なら視界あり
            float dirX = dx / dist;                                                  // 単位ベクトルX
            float dirY = dy / dist;                                                  // 単位ベクトルY
            int tileSize = _mapData->GetTileSize();                                  // タイルサイズ取得
            if(tileSize <= 0) return true;                                           // タイルサイズ不正なら視界あり
            // サンプリング間隔：タイルの半分（必要なら調整）
            float step = static_cast<float>(tileSize) * 0.5f;
            int steps = static_cast<int>(dist / step);
            // 先端（敵位置）付近は無視するため最後のサンプルは除外する
            for(int i = 1; i < steps; ++i)
            {
                float sxamp = sx + dirX * (i * step);                                // サンプル点X
                float syamp = sy + dirY * (i * step);                                // サンプル点Y
                int txi = static_cast<int>(sxamp) / tileSize;                        // タイル座標X
                int tyi = static_cast<int>(syamp) / tileSize;                        // タイル座標Y
                // マップ外は遮蔽物ではないと扱う（必要なら変更）
                int chipNo = _mapData->CheckHitMapChip(txi, tyi);                    // 該当タイルのチップ番号
                if(chipNo != 0)
                {
                    // 非ゼロを遮蔽物と判断（必要な例外があればここでchipNoを除外）
                    return false;                                                    // ないならFALSE
                }
            }
            return true;                                                             // あるならTRUE
        };

    // ターゲットが有効か？（存在・使用中・距離内）
    auto IsValidTarget = [&](EnemyBase* e)->bool
        {
            if(!e) { return false; }                                                 // 敵存在チェック
            if(!e->GetUse()) { return false; }                                       // 使用フラグチェック
            float dx = static_cast<float>(e->GetX()) - static_cast<float>(px);       // 敵とプレイヤーのx軸距離
            float dy = static_cast<float>(e->GetY()) - static_cast<float>(py);       // 敵とプレイヤーのy軸距離
            float dist = std::sqrt(dx * dx + dy * dy);                               // 距離
            if(dist > 800.0f) return false;                                          // 800以上だったらターゲット無効かする


            float playerSampleY = static_cast<float>(_player->GetY() - _player->GetHH()); // 足元基準 -> センター
            float enemySampleY = static_cast<float>(e->GetY() - e->GetHH());
            if(!HasLineOfSight(static_cast<float>(px), playerSampleY, static_cast<float>(e->GetX()), enemySampleY))
            {
                return false;
            }
            return true;                                                                // それ以外は有効

        };

    // ダッシュ中：現在ターゲットのみON
    if(_player->GetIsMagnet() && nearestEnemy && _player->GetMagnetnum() > 0)
    {
        SetCursorFor(nearestEnemy);                                                     // 現在のターゲット以外をOFFにする
        _player->SetAttack(true);                                                       // プレイヤーの攻撃フラグをセット

        const float dashSpeed = 40.0f;                                                  // ダッシュ速度
        float dx = static_cast<float>(nearestEnemy->GetX()) - static_cast<float>(px);   // 敵へのベクトルX
        float dy = static_cast<float>(nearestEnemy->GetY()) - static_cast<float>(py);   // 敵へのベクトルY
        float dist = std::sqrt(dx * dx + dy * dy);                                      // 距離
        if(dist < 0.0001f) { dist = 0.0001f; }                                          // 0除算防止

        float next_px = px + (dx / dist * dashSpeed);                                   // 次フレームでのプレイヤー候補X
        float next_py = py + (dy / dist * dashSpeed);                                   // 次フレームでのプレイヤー候補Y


        if(IsHitBox(
            static_cast<int>(next_px), static_cast<int>(next_py),
            static_cast<int>(_player->GetHW()), static_cast<int>(_player->GetHH()),
            static_cast<int>(nearestEnemy->GetX()), static_cast<int>(nearestEnemy->GetY()),
            static_cast<int>(nearestEnemy->GetHW()), static_cast<int>(nearestEnemy->GetHH())
        ) != 0)
        {
            _hitStopCnt = 25;                                                           // ヒットストップ時間セット
            StartCameraShake(25, 25.0f);                                                // カメラ揺れ開始

            _player->SetIsMagnet(false);                                                // 引力（マグネット）状態解除
            _player->SetNoGravity(true);                                                // 無重力フラグセット
            _player->SetNoGravityTimer(25);                                             // 無重力タイマーセット
            _player->SetHighJump(true);                                                 // ハイジャンプフラグセット
            _player->SetAttack(false);                                                  // 攻撃フラグ解除
            _player->SetCanDash(true);                                                  // ダッシュ可能にする


            for(auto& b1 : _boss1)
            {
                if(b1 == nearestEnemy)
                {
                    b1->SetBoss1Damage();          // Boss1固有のダメージ処理
                }
            }

            for(auto& b2 : _boss2)
            {
                if(b2 == nearestEnemy)
                {
                    b2->SetBoss2Damage();          // Boss2固有のダメージ処理
                }
            }

            for(auto& b3 : _boss3)
            {
                if(b3 == nearestEnemy)
                {
                    b3->SetBoss3Damage();          //  Boss3固有のダメージ処理
                }
            }

            const float hitGap = 100.0f;                                    // 敵の中心からの距離　HITGAP:引力キックしたあと敵をの後ろに行くように
            float dirX = dx / dist;                                         // プレイヤーが敵に引力キックするときのベクトル方向　X
            float dirY = dy / dist;                                         // プレイヤーが敵に引力キックするときのベクトル方向　Y

            px = static_cast<int>(nearestEnemy->GetX()) + dirX * hitGap;   // 引力キックした後の位置を決める
            py = static_cast<int>(nearestEnemy->GetY()) + dirY * hitGap;

            nearestEnemy->SetHP(nearestEnemy->GetHP() - 1);                 // 敵にダメージを与える
            nearestEnemy = nullptr;                                         // ロック解除
            _player->SetJumpnum(1);                                         // 敵を引力キックした後、ジャンプ可能にする

            _player->SetKickJumpDown(true);                                 // 引力攻撃した後のジャンプダウンか
            SetCursorFor(nullptr);                                          // 全OFF
        }
        else
        {
            _player->SetJumpnum(0);                                         // ダッシュ中はジャンプ不可
            float moveX = next_px - px;
            float moveY = next_py - py;
            MapData::HITSLIDE hitSlide;                                     // 壁衝突判定
            MYRECT rc = _player->GetHitRectFromChara();                     // プレイヤーの当たり矩形を取得
            hitSlide = _mapData->IsHitBox                                   // 壁衝突
            (
                static_cast<int>(rc.x),
                static_cast<int>(rc.y),
                static_cast<int>(rc.w),
                static_cast<int>(rc.h),
                static_cast<int>(moveX),
                static_cast<int>(moveY)
            );
            if(hitSlide.hit == 0)
            {                                                                // 壁に当たらなかった場合は通常通り移動

                px = static_cast<int>(next_px);
                py = static_cast<int>(next_py);
            }
            else
            {                                                                // 壁に当たった場合は押し出し量だけ座標を補正

                px = static_cast<int>(_player->GetX() + hitSlide.slide_x);
                py = static_cast<int>(_player->GetY() + hitSlide.slide_y);

                // Magnet解除
                _player->SetIsMagnet(false);
                _player->SetAttack(false);
            }
        }
    }


    if(!IsValidTarget(nearestEnemy))
    {
        nearestEnemy = nullptr;                                               // ダッシュしていない：ターゲットの妥当性を確認（無効なら解除）
        SetCursorFor(nullptr);
    }
    else
    {
        SetCursorFor(nearestEnemy);                                           // 有効なら維持（スティック無入力でも消さない）
    }

    if(_player->GetIsMagnet())
    {
        // ダッシュ中は現在の nearestEnemy を維持するだけ
        // スティック入力は無視）
    }
    else
    {
        float stickX = gPad.stickRX;                                              // 右スティック入力がある場合のみ、狙い先を再選出
        float stickY = gPad.stickRY;
        float len = std::sqrt(stickX * stickX + stickY * stickY);
        if(len > 0.001f)
        {
            // 向きだけ使う（正規化）
            stickX /= len;
            stickY /= len;

            EnemyBase* best = nullptr;                                            // 「いま一番いい敵」を入れておく箱。まだ見つかってないから空っぽ
            float bestDot = -2.0f;                                                // スティックの向きと敵の向きがどれだけ似ているかを表す点数の箱。
            // 点数は -1?1 の間だけど、最初に -2 にして「まだ点数が無い」ことを表している 
            float bestDist = 999;                                                 // 同じくらい良い敵がいたときに「近い方」を選ぶための距離の箱。
            // 最初は大きな数にしておいて、見つかった敵の距離で小さくしていくよ。 
            const float kLockonMaxDist = 700.0f;

            auto tryCandidate = [&](EnemyBase* c)
                {
                    if(!c || !c->GetUse()) return;

                    float playerSampleY = static_cast<float>(_player->GetY() - _player->GetHH());
                    float candidateSampleY = static_cast<float>(c->GetY() - c->GetHH());
                    if(!HasLineOfSight(static_cast<float>(px), playerSampleY, static_cast<float>(c->GetX()), candidateSampleY))
                    {
                        return;
                    }

                    float dx = static_cast<float>(c->GetX() - px);                 // 敵とプレイヤーのX軸の距離
                    float dy = static_cast<float>(c->GetY() - py);                 // 敵とプレイヤーのY軸の距離
                    float dist = std::sqrt(dx * dx + dy * dy);                     // 距離
                    if(dist > kLockonMaxDist || dist < 0.0001f) return;            // 最大距離外、またはほぼ同一位置なら無視




                    float dirX = dx / dist;                                        // 敵方向の単位ベクトル
                    float dirY = dy / dist;

                    float dot = stickX * dirX + stickY * dirY;                     // スティック向きと敵方向の内積（1に近いほど同方向）


                    if(dot <= 0.0f) return;                                        // dotが0以下ならこの敵は狙わないでスキップする


                    if(dot > bestDot || (dot == bestDot && dist < bestDist))       // 角度優先、同値なら距離が近い方を採用
                    {
                        bestDot = dot;                                             // 一番近い角度
                        bestDist = dist;                                           // 同じ向きなら近い方を選ぶ
                        best = c;                                                  // これを「いま一番いい敵」として保存する
                    }



                };

            // 全ての敵候補を試す
            for(auto& e : _enemy)         tryCandidate(e);                  // 通常敵リストを検討
            for(auto& e2 : _enemy2)       tryCandidate(e2);                 // 敵2リストを検討
            for(auto& e1 : _enemy1NoMove) tryCandidate(e1);                 // 固定敵リストを検討
            for(auto& b1 : _boss1)        tryCandidate(b1);                 // ボス1リストを検討
            for(auto& b2 : _boss2)        tryCandidate(b2);                 // ボス2リストを検討
            for(auto& b3 : _boss3)        tryCandidate(b3);                 // ボス3リストを検討

            if(best && best != nearestEnemy)
            {
                nearestEnemy = best;
                SetCursorFor(nearestEnemy); // 新しいターゲットに切替
            }
        }

        else
        {
            // スティック入力が無い場合の挙動：

            if(!_easymode)                                                        // ノーマルモードで敵をロックオンしたあとでも解除されないように
            {                                                                     // 一回でもロックオンしたらずっとロックオン状態。
                                                                                  // 範囲外と新しいターゲットの場合以外のみ
                SetCursorFor(nearestEnemy);
            }
            else                                                                  // イージーモードなら自動選出
            {
                if(!nearestEnemy)
                {
                    EnemyBase* pick = nullptr;                                    // 「いま一番いい敵」を入れておく箱。まだ見つかってないから空っぽ
                    float pickDist = 1e9f;                                        // 現在の候補までの最短距離（初期は大きな値）
                    const float kAutoMaxDist = 700.0f;                            // 自動選出で許容する最大距離



                    auto consider = [&](EnemyBase* c)
                        {
                            if(!c || !c->GetUse()) return;
                            if(!IsValidTarget(c)) return;
                            float dx = static_cast<float>(c->GetX()) - static_cast<float>(px);
                            float dy = static_cast<float>(c->GetY()) - static_cast<float>(py);
                            float d = std::sqrt(dx * dx + dy * dy);
                            if(d < pickDist && d <= kAutoMaxDist)
                            {
                                pickDist = d;
                                pick = c;
                            }
                        };

                    for(auto& e : _enemy)         consider(e);                   // 通常敵リストを検討
                    for(auto& e2 : _enemy2)       consider(e2);                  // 敵2リストを検討
                    for(auto& e1 : _enemy1NoMove) consider(e1);                  // 固定敵リストを検討
                    for(auto& b1 : _boss1)        consider(b1);                  // ボス1リストを検討
                    for(auto& b2 : _boss2)        consider(b2);                  // ボス2リストを検討
                    for(auto& b3 : _boss3)        consider(b3);                  // ボス3リストを検討

                    if(pick)
                    {
                        nearestEnemy = pick;                                     // 候補が見つかれば nearestEnemy に設定しカーソルを付ける
                        SetCursorFor(nearestEnemy);
                    }
                }
            }
        }
    }

    // ボタンで攻撃開始
    if((gPad._trg & PAD_INPUT_5) && _player->GetMagnetnum() > 0)
    {
        if(!nearestEnemy && _easymode)                                   // まだロックしている敵がいなくて、イージーモードなら自動で敵を選ぶ
        {
            EnemyBase* pick = nullptr;                                   // 「これが一番いい敵だ！」と一時的に入れておく箱（最初は空）
            float pickDist = 1e9f;                                       // その敵までの距離を入れる箱。最初はめちゃくちゃ大きな数にしておく
            const float kAutoMaxDist = 700.0f;                           // 自動で選べる範囲の最大距離（700ピクセルくらい）
            auto consider = [&](EnemyBase* c)                            // consider は「この敵どうかな？」って試すための小さな関数（ラムダ）
                {
                    if(!c || !c->GetUse()) return;
                    if(!IsValidTarget(c)) return;
                    float dx = static_cast<float>(c->GetX()) - static_cast<float>(px);
                    float dy = static_cast<float>(c->GetY()) - static_cast<float>(py);
                    float d = std::sqrt(dx * dx + dy * dy);
                    if(d < pickDist && d <= kAutoMaxDist)                //見つけた敵の中で一番近くてかつ700以内の距離であれば
                    {
                        pickDist = d;                                    // 一番近い距離を更新する
                        pick = c;                                        // その敵を「一番いい敵」として保存する
                    }
                };

            //配列
            for(auto& e : _enemy)         consider(e);                   // 通常敵を検討
            for(auto& e2 : _enemy2)       consider(e2);                  // 敵2を検討
            for(auto& e1 : _enemy1NoMove) consider(e1);                  // 固定敵を検討
            for(auto& b1 : _boss1)        consider(b1);                  // ボス1を検討
            for(auto& b2 : _boss2)        consider(b2);                  // ボス2を検討
            for(auto& b3 : _boss3)        consider(b3);                  // ボス3を検討

            if(pick)
            {
                nearestEnemy = pick;                                     // 候補が見つかれば nearestEnemy に設定しカーソルを付ける
                SetCursorFor(nearestEnemy);
            }
            else
            {
                return;                                                  // 候補なし -> 攻撃開始しない
            }
        }

        if(!nearestEnemy) return;

        // 既存の攻撃開始処理（nearestEnemy が存在する）
        float dx = static_cast<float>(nearestEnemy->GetX()) - static_cast<float>(px);   //敵とプレイヤーのX軸距離
        float dy = static_cast<float>(nearestEnemy->GetY()) - static_cast<float>(py);   //敵とプレイヤーのY軸距離
        float dist = std::sqrt(dx * dx + dy * dy);                                      //内積
        if(dist > 0.0001f)
        {
            _player->SetDirection(dx / dist, dy / dist);                                // 攻撃方向を設定
            _player->SetArrow((dx < 0.0f) ? -1 : 1);                                    // 向きを設定
        }
        else
        {
            _player->SetDirection(static_cast<float>(_player->GetArrow()), 0.0f);       // 近接時のフォールバック
        }

        if(nearestEnemy->GetX() < px)
        {
            _player->ChangeMotion(PT_PLAYER_L_KICK_1);                                  // 左向けキックモーション
        }
        else
        {
            _player->ChangeMotion(PT_PLAYER_R_KICK_1);                                  // 右向けキックモーション
        }
        _player->SetJumpnum(_player->GetJumpnum() - 1);
        _player->SetIsMagnet(true);                                                     // 引力状態をセット
        _player->SetHitNoCnt(40);                                                       // 無敵時間セット
        _player->SetDamageInvincible(false);                                            // ダメージ無敵の設定解除
    }
    _player->SetX(px);                                                                  // 計算したpxでプレイヤーX座標を更新
    _player->SetY(py);                                                                  // 計算したpyでプレイヤーY座標を更新
}
// 弾処理
void SceneGameMain::ProcessBullet(std::vector<Bullet*>& bullet)
{
	// 弾の処理
    for (auto* bullet : bullet)
    {
		// 使用中の弾のみ処理
		if(bullet->GetUse())// 使用中だったら
        {
			float oldX = bullet->GetX();                // 弾の古いX座標を保存
			float oldY = bullet->GetY();                // 弾の古いY座標を保存

			bullet->Process();                          // 弾の処理

			float mx = bullet->GetX() - oldX;           // 弾の移動量Xを計算
			float my = bullet->GetY() - oldY;           // 弾の移動量Yを計算

			CheckBulletMapCollision(bullet, mx, my);    // 弾とマップの当たり判定チェック
        }
    }
}

// ボス弾処理
void SceneGameMain::ProcessBossBullet(std::vector<BossBullet*>& bossbullet) const
{
    for(auto* bossbullet : bossbullet)
    {
        if(bossbullet->GetUse())
        {
            float oldX = bossbullet->GetX();
            float oldY = bossbullet->GetY();
            bossbullet->Process();
            float mx = bossbullet->GetX() - oldX;
            float my = bossbullet->GetY() - oldY;
          

            // マップ外に出たら消す（ワールド矩形外判定）
            if(_mapData)
            {
                int worldW = _mapData->GetWorldSizeW();
                int worldH = _mapData->GetWorldSizeH();
                MYRECT rc = bossbullet->GetHitRectFromChara();

                // ワールド(0,0,worldW,worldH)の外なら消去
                if(IsHitBox(rc.x, rc.y, rc.w, rc.h, 0, 0, worldW, worldH) == 0)
                {
                    bossbullet->SetUse(false);
                }
            }
        }
    }
}


void SceneGameMain::DelayChipErase()
{
    // 崩壊「前」アニメ（警告アニメ）
    static const int kPreFrames[] = { 5, 68, 69, 68, 69,  68, 69, 68, 69 , 68, 69, 68, 69 };
    static const int kPreLen = sizeof(kPreFrames) / sizeof(kPreFrames[0]);
    const int kPreViewCnt = 3;   // 1コマ表示フレーム数
    const int kPreDuration = 30; // 崩壊まで固定（既存仕様）

    // 崩壊「後」アニメ（瓦礫に遷移 → 以降は最後のコマで静止）
    static const int kPostFrames[] = { 70, 71, 72, 73 };
    static const int kPostLen = sizeof(kPostFrames) / sizeof(kPostFrames[0]);
    const int kPostViewCnt = 8; // 1コマ表示フレーム数

    // 復活直前の「逆再生」アニメ（崩壊の逆順で一周のみ）
    // 瓦礫(73)→…→元(5) の流れ
    static const int kReviveFrames[] = { 73, 72, 71, 70,5 };
    static const int kReviveLen = sizeof(kReviveFrames) / sizeof(kReviveFrames[0]);
    const int kReviveViewCnt = 10; // 1コマ表示フレーム数

    // 復活タイミング（元コードに合わせて210F）
    const int kReviveFrame = 210;
    const int kReviveDuration = kReviveLen * kReviveViewCnt;
    const int kReviveStart = kReviveFrame - kReviveDuration; // 逆再生開始フレーム

    for (auto it = _delayedChipErase.begin(); it != _delayedChipErase.end(); )
    {
        it->timer++;

        // 1) 崩壊「前」アニメ（当たり判定あり）
        if(it->timer < kPreDuration) 
        {
            int idx = it->timer / kPreViewCnt;
            if(idx >= kPreLen) { idx = kPreLen - 1; }
            _mapData->SetChip(it->x, it->y, kPreFrames[idx]);
            ++it;
            continue;
        }

        // 2) 復活直前までは、崩壊「後」アニメを一周だけ進めて最後のコマで静止
        if(it->timer < kReviveStart) 
        {
            int progressed = (it->timer - kPreDuration) / kPostViewCnt;
            int postIdx = progressed;
            if(postIdx >= kPostLen) { postIdx = kPostLen - 1; } // 末尾で静止
            _mapData->SetChip(it->x, it->y, kPostFrames[postIdx]);
            ++it;
            continue;
        }

        // 3) 復活直前の「逆再生」アニメ（1周のみ）
        if(it->timer < kReviveFrame) {
            int revIdx = (it->timer - kReviveStart) / kReviveViewCnt;
            if(revIdx >= kReviveLen) { revIdx = kReviveLen - 1; }
            _mapData->SetChip(it->x, it->y, kReviveFrames[revIdx]);
            ++it;
            continue;
        }

        // 4) 復活: 見た目を元のタイルへ戻し、キューから取り除く
        _mapData->SetChip(it->x, it->y, it->origChipNo);
        it = _delayedChipErase.erase(it);
    }
}

// ゲームオーバー判定
bool SceneGameMain::IsGameOver()
{
	// プレイヤーが存在しなかったらゲームオーバー
	if(_player == nullptr)          // プレイヤーが存在しなかったら
    {
		return true;                //ゲームオーバー
	}

	// プレイヤーの体力が0以下の場合、ゲームオーバー
	if(_player->GetHP() <= 0)       // プレイヤーの体力が0以下だったら
    {
		return true;                // ゲームオーバー
	}

	return false;                   // ゲームオーバーではない
}

// プレイヤーリスポーン処理
void SceneGameMain::RespawnPlayer()
{
	// プレイヤーが存在しない場合は何もしない
    if(!_player)
    {
		return;
    }

	_player->SetPos(_playerStartPos);                                   // プレイヤーの位置をリスポーン地点に戻す
	_player->SetArrow(_playerStartArrow);                               // プレイヤーの向きをリスポーン地点の向きに戻す

	_player->SetHP(_player->GetMaxHP());                                // 体力を全回復
	_player->SetHitNoCnt(60);                                           // 無敵時間を設定
	_player->SetDamageInvincible(true);                                 // 無敵を有効にする

	_player->ResetLandingFlag();                                        // 着地フラグをリセット
	_player->SetIsMagnet(false);                                        // 引力キック状態解除
	_player->SetNoGravity(false);                                       // 無重力状態解除
	_player->SetNoGravityTimer(0);                                      // 無重力タイマーをリセット
	_player->SetLaunchPadCooldown(0);                                   // 発射台のクールダウンをリセット

    _player->SetStand(1);                                               // 立ち状態に
    _player->SetJumpnum(1);                                             // ジャンプ回数を回復
    _player->SetAttack(false);                                          // 攻撃フラグ解除
    _player->SetHighJump(false);                                        // ハイジャンプフラグ解除
    _player->SetGravity(0);                                             // 落下を止める

	_cam._pos = VGet(_player->GetX(), _player->GetY() + 500, 0.0f);     // カメラ位置をプレイヤー位置にリセット
}

// ステージ開始処理
void SceneGameMain::ProcessStaging()
{
	// ステージ開始処理
    switch(_start)
    {
	    case Staging::STAGE_START:                                          // ステージ開始
        {
            // ゲーム開始前の点滅処理
			if(!_flash_active && !_fading_out_requested)                    // 点滅が未開始かつフェードアウトしていないならなら
            {
				_flash_active = true;                                       // 点滅開始
				_flash_timer = _flash_duration;                             // 点滅継続時間をセット
				_flash_visible = true;                                      // 最初は表示状態にする
            }

			// 点滅処理
			if(_flash_active)                                               // 点滅中なら
            {
				// 点滅間隔ごとに表示/非表示を切り替え
				if((_flash_timer % _flash_interval) == 0)                   // 点滅間隔ごとに
                {
					_flash_visible = !_flash_visible;                       // 表示/非表示を切り替え
                }
				_flash_timer--;                                             // 点滅タイマーを減らす
				// 点滅完了判定
				if(_flash_timer <= 0)                                       // 点滅完了したら
                {
					_flash_active = false;                                  // 点滅完了
					_flash_visible = false;                                 // 最終的に非表示にする
					ColorFadeOut(0, 0, 0, 60);                              // 黒でフェードアウト開始
					_fading_out_requested = true;                           // フェードアウト開始フラグをセット
                }
            }

			// フェードアウト処理
			if(_fading_out_requested)                                       // フェードアウト中なら
            {
				// フェードアウト完了判定
				if(IsColorFade() == 0)                                      // フェードアウト完了したら
                {
					_fading_out_requested = false;                          // フェードアウト完了フラグをクリア
					_start = Staging::STAGE_NONE;                           // ステージ開始処理完了
					_gamePause = 0;                                         // ゲーム再開

					_startTimer = GetNowCount();                            // ステージ開始時間を記録

					ColorFadeIn(20);                                        // フェードイン開始
                }
            }
            break;
        }
    }
}

// キャラクター処理
void SceneGameMain::ProcessCharacter()
{
    // 非同期読み込み完了を待ってからBGMを再生する
	if(_bgm && !_soundplay)                                                 // BGMがセットされていてまだ再生していない場合
    {
		// 非同期の読み込み完了を待つ
		if(gGlobal != nullptr && gGlobal->IsLoadFinish() != 0)              // 読み込み完了したら
        {
			_bgm->SetVolume(100);                                           // BGM音量を設定
			_bgm->Play();                                                   // BGM再生
			_soundplay = true;                                              // 再生する
        }
    }

	// --- プレイヤー死亡時のフェード処理 ---
	if(_deathFadeState != DeathFadeState::DEATH_FADE_NONE)                  // フェード中の場合
    {
		_deathfedeTimer++;                                                  // フェード時間を進める
		// フェード状態ごとの処理
		if(_deathFadeState == DeathFadeState::DEATH_FADE_OUT)               // フェードアウト中
        {
			// フェードアウト完了判定
			if(_deathfedeTimer >= _deathfadedureation)                      // フェードアウト時間に達したら
            {
				RespawnPlayer();                                            // プレイヤーリスポーン処理
                if(_bgm)
                {
					_bgm->SetVolume(100);                                   // 音量を元に戻す
					_bgm->Play();                                           // BGM再生
                }
				_deathFadeState = DeathFadeState::DEATH_FADE_WAIT;          // フェードアウト完了後の待機状態へ移行
				_deathfedeTimer = 0;                                        // タイマーリセット
            }
        }
		else if(_deathFadeState == DeathFadeState::DEATH_FADE_WAIT)         // 待機状態
        {
			// 一定時間待機後、フェードイン開始
			if(_deathfedeTimer >= _deathWaitDuration)                       // 待機時間に達したら
            {
				_deathFadeState = DeathFadeState::DEATH_FADE_IN;            // フェードイン開始
				_deathfedeTimer = 0;                                        // タイマーリセット
            }
        }
		else if(_deathFadeState == DeathFadeState::DEATH_FADE_IN)           // フェードイン中
        {
			// フェードイン完了判定
			if(_deathfedeTimer >= _deathfadedureation)                      // フェードイン時間に達したら
            {
				_deathFadeState = DeathFadeState::DEATH_FADE_NONE;          // フェード完了
				_deathfedeTimer = 0;                                        // タイマーリセット
				_gamePause = 0;                                             // ゲーム再開
            }
        }
		return;                                                             // フェード中は他の処理を行わない
    }

	// ゲームオーバー判定
	if(IsGameOver())                                                        // ゲームオーバーの場合
    {
		// プレイヤーの体力が0以下の場合、フェード開始
		if(_player != nullptr && _player->GetHP() <= 0)                     // プレイヤーの体力が0以下だったら
        {
			// フェード開始していない場合、フェード開始処理
			if(_deathFadeState == DeathFadeState::DEATH_FADE_NONE)          // フェード未開始の場合
            {
				_deathFadeState = DeathFadeState::DEATH_FADE_OUT;           // フェードアウト開始
				_deathfedeTimer = 0;                                        // フェードタイマーリセット
                _gamePause = 1;                                             // ゲーム処理を止める

				// BGM停止
				if(_bgm)                                                    // BGMがセットされていたら
                {
					_bgm->Stop();                                           // BGM停止
                }
				// 効果音再生
				if(_oneshot)                                                // 効果音がセットされていたら
                {
					_oneshot->Play();                                       // 効果音再生
                }

				_deathse->Play();                                           // 死亡SE再生
            }
        }
		return;                                                             // ゲームオーバー時は他の処理を行わない
    }

	// --- ゲームクリア処理 ---
    if(!_goalActive && _stageno == 3)
    {
		bool anyBossAlive = false;                                          // ボスが一体でも生きているか
		// ボス1
        for(auto& b1 : _boss1)
        {
			// ボスが生きているかチェック
			if(b1 && b1->GetUse())                                          // ボス1が生きているか
            {
				anyBossAlive = true;                                        // ボス1が生きている
                break; 
            }
        }
		// ボス1が生きていたらボス2をチェック
		if(!anyBossAlive)                                                   // ボスが生きているか
        {
			// ボス2
            for(auto& b2 : _boss2)
            {
				// ボスが生きているかチェック
				if(b2 && b2->GetUse())                                      // ボス2が生きていたら
                {
					anyBossAlive = true;                                    // ボス2が生きている
                    break;
                }
            }
        }
		// ボス2が生きていたらボス3をチェック
		if(!anyBossAlive)                                                   // ボスが生きているか
        {
            for(auto& b3 : _boss3)
            {
                if(b3 && b3->GetUse())
                {
                    anyBossAlive = true;
                    break;
                }
            }
        }

		// 全ボス撃破でゴール有効化
		if(!anyBossAlive)                                                   // ボスが全て倒されたら
        {
			_goalActive = true;                                             // ゴール有効化
			// 効果音再生
			if(_voicedeath)                                                 // 効果音がセットされていたら
            {
				_voicedeath->Play();                                        // 効果音再生
            }
        }
    }

    // カメラ位置をプレイヤーの位置に
	if(_player != nullptr)                                                 // プレイヤーが存在する場合
    {
        _cam._pos = VGet
                    (
						static_cast<float>(_player->GetX()),                // X座標
						static_cast<float>(_player->GetY() - 250),          // Y座標（少し上に移動）
						0.0f                                                // Z座標
					);                                                      // カメラ位置をプレイヤーの位置にセット
    }

	UpdateCameraShake();                                                    // カメラシェイクを更新
	_cam._pos.x += _shake_offset_x;                                         // カメラシェイクのX軸を適用
	_cam._pos.y += _shake_offset_y;                                         // カメラシェイクのY軸を適用

   
    MagnetAttack();
    
	DelayChipErase();                                                       // チップの遅延消去処理

	ProcessChara();                                                         // キャラの計算処理

    ProcessBullet(_enemyBullet);                                            // エネミー2の弾の更新
    HitCheckPlayerEnemy2Bullet(_player, _enemyBullet);                      // プレイヤーとエネミー2の弾の当たり判定
	ProcessBossBullet(_bossBullet);                                         // ボスの弾の更新
    HitCheckPlayerGoal(_player, _goal);                                     // ゴールとの当たり判定
	HitCheckPlayerBossBullet(_player, _bossBullet);                         // プレイヤーとボスの弾の当たり判定
	CleanUpEffect();                                                        // エフェクト削除
	HitDamageChip();                                                        // プレイヤーとダメージチップの当たり判定
	_cam.Process();                                                         // カメラ処理

	ProcessEventBox();                                                      // イベントボックス処理
}

// 計算処理
void SceneGameMain::Process()
{
    // --- タイトルフェード処理優先 ---
	if(_title_fade_requested)                                                                   // タイトルへ戻るフェード要求がある場合
    {
        // フェード中か完了かをチェック
		if(IsColorFade() == 0)                                                                  // フェードアウト完了したら
        {
			_title_fade_requested = false;                                                      // フェード要求をしない
			SceneBase* scene = new SceneGameTitle();                                            // タイトルへ
			ChangeScene(scene);                                                                 // シーン変更
			return;                                                                             // 処理終了
        }
		return;                                                                                 // フェード中は他処理を止める
    }

    // メニュー開閉と一時停止制御
	if(gPad._trg & PAD_INPUT_8)                                                                 // メニューボタンが押されたら
    {
		_gameMenu->SetGameMenu(true);                                                           // メニューを開く
		_gamePause = 1;                                                                         // ゲーム一時停止
    }

	// メニュー処理
	if(_gameMenu->IsGameMenu())                                                                 // メニューが開いている場合
    {
		_gameMenu->Process();                                                                   // メニューのフレーム処理
		// メニュー選択の処理
		switch(_gameMenu->GetSelectGemeMenu())                                                  // メニュー選択に応じた処理
        {
            case SceneGameMenu::GameMenu::RESTART:                                              // リスタート選択
            {
				_gameMenu->ResetSelect();                                                       // メニュー選択リセット
				_gameMenu->SetGameMenu(false);                                                  // メニューを閉じる

				gPad._trg &= ~PAD_INPUT_1;                                                      // 決定ボタンの誤伝播を防止

				_startInputDelay = 6;                                                           // 再び入力するまでの猶予

				_gamePause = 0;                                                                 // ゲーム再開
                break;
            }
			case SceneGameMenu::GameMenu::MODE:                                                 // モード切替選択
            {
				_gameMenu->ResetSelect();                                                       // メニュー選択リセット
				_gameMenu->SetGameMenu(false);                                                  // メニューを閉じる

				_easymode = !_easymode;                                                         // モード切替

				// グローバル設定にも反映
				if(gGlobal)                                                                     // グローバルが存在する場合
                {
					gGlobal->SetEasyMode(_easymode);                                            // グローバル設定に反映
                }

				gPad._trg &= ~PAD_INPUT_1;                                                      // 決定ボタンの誤伝播を防止
				_startInputDelay = 6;                                                           // 再び入力するまでの猶予
				_gamePause = 0;                                                                 // ゲーム再開
                break;
            }
			case SceneGameMenu::GameMenu::TITLE:                                                // タイトルへ戻る選択
            {
				_gameMenu->ResetSelect();                                                       // メニュー選択リセット
				_gameMenu->SetGameMenu(false);                                                  // メニューを閉じる

				// BGM停止
				if(_bgm)                                                                        // BGMがセットされていたら
                {
					_bgm->Stop();                                                               // BGM停止
                }

                ColorFadeOut(0, 0, 0, 60);                                                      // フェードアウト
				_title_fade_requested = true;                                                   // タイトルへ戻るようにする
				_gamePause = 1;                                                                 // ゲーム一時停止

				gPad._trg &= ~PAD_INPUT_1;                                                      // 決定ボタンの誤伝播を防止
                return;                                                                         // これ以上処理しない
            }
            case SceneGameMenu::GameMenu::HOWTO:												// 遊び方選択
            {
                _gameMenu->ResetSelect();                                                       // メニュー選択リセット
                _gameMenu->SetGameMenu(false);                                                  // メニューを閉じる
            }
         
        }

        // メニューが開いている間はフレーム処理を止める
		if(_gameMenu->IsGameMenu())                                                             // メニューがまだ開いている場合
        {
			return;                                                                             // フレーム処理を止める
        }
    }

    // 先にゴールフェードをチェック
	if(_goalFadeRequested)                                                                      // ゴールフェード要求がある場合
    {
        // フェードが完了したらシーンを遷移
		if(IsColorFade() == 0)                                                                  // フェードアウト完了したら
        {
			// ステージクリアシーンへ遷移
			switch(_goalFadeTargetStage)                                                        // ゴール到達ステージに応じて遷移先を変更
            {
			    case 1:                                                                         // ステージ1クリア
                {
					SceneBase* scene = new SceneGameStageClear(1);                              // ステージ1クリアシーンへ
					ChangeScene(scene);                                                         // シーン変更
                    break;
                }
				case 2:                                                                         // ステージ2クリア
                {
					SceneBase* scene = new SceneGameStageClear(2);                              // ステージ2クリアシーンへ
					ChangeScene(scene);                                                         // シーン変更
                    break;
                }
				case 3:                                                                         // ステージ3クリア（エンディングシナリオへ）
                {
					SceneBase* scene = new SceneGameEndingScenario(_goalFadeTargetStage);       // エンディングシナリオシーンへ
					ChangeScene(scene);                                                         // シーン変更
                    break;
                }
            }
            return;                                                                             // 遷移済みなので処理終了
        }
		return;                                                                                 // フェード中は他処理を止める
    }

	// --- プレイヤー死亡時のフェード処理 ---
	if(_deathFadeState != DeathFadeState::DEATH_FADE_NONE)                                      // フェード中の場合
    {
		_deathfedeTimer++;                                                                      // フェード時間を進める
		if(_deathFadeState == DeathFadeState::DEATH_FADE_OUT)                                   // フェードアウト中
        {
			// フェードアウト完了判定
			if(_deathfedeTimer >= _deathfadedureation)                                          // フェードアウト時間に達したら
            {
				RespawnPlayer();                                                                // プレイヤーリスポーン処理
				_player->SetToStandMotion();                                                    // 立ちモーションに変更
                if(_bgm)
                {
					_bgm->Play();                                                               // BGM再生
					_bgm->SetVolume(100);                                                       // 音量を元に戻す
                }
				_deathFadeState = DeathFadeState::DEATH_FADE_WAIT;                              // フェードアウト完了後の待機状態へ移行
				_deathfedeTimer = 0;                                                            // タイマーリセット
            }
        }
		else if(_deathFadeState == DeathFadeState::DEATH_FADE_WAIT)                             // 待機状態
        {
			// 一定時間待機後、フェードイン開始
			if(_deathfedeTimer >= _deathWaitDuration)                                           // 待機時間に達したら
            {
				_deathFadeState = DeathFadeState::DEATH_FADE_IN;                                // フェードイン開始
				_deathfedeTimer = 0;                                                            // タイマーリセット
            }
        }
		else if(_deathFadeState == DeathFadeState::DEATH_FADE_IN)                               // フェードイン中
        {
			// フェードイン完了判定
			if(_deathfedeTimer >= _deathfadedureation)                                          // フェードイン時間に達したら
            {
				_deathFadeState = DeathFadeState::DEATH_FADE_NONE;                              // フェード完了
				_deathfedeTimer = 0;                                                            // タイマーリセット
				_gamePause = 0; 											                    // ゲーム再開
            }
        }
    }

	// --- スタート直後の入力猶予処理 ---
	if(_startInputDelay > 0)                                                                    // スタート直後の入力猶予中
    {
		gPad._trg = 0;                                                                          // 全キー無効化
		gPad._key &= ~(PAD_INPUT_LEFT | PAD_INPUT_RIGHT);                                       // 左右キーも無効化
		_startInputDelay--;                                                                     // 猶予時間を減らす
    }

	// --- 通常のゲーム処理 ---
	if(_gamePause == 0)                                                                         // ゲーム一時停止中でなければ
    {
		ProcessCharacter();                                                                     // キャラクター処理
    }
	ProcessStaging();                                                                           // ステージング処理

    // カメラ位置をプレイヤーの位置に
	if(_player != nullptr)                                                                      // プレイヤーが存在する場合
    {
        _cam._pos = VGet
                    (
						static_cast<float>(_player->GetX()),                                    // X座標
						static_cast<float>(_player->GetY() - 250),                              // Y座標（少し上に移動）
						0.0f                                                                    // Z座標
					);                                                                          // カメラ位置をプレイヤーの位置にセット
    }

	_cam._pos.x += _shake_offset_x;                                                             // カメラシェイクのX軸を適用
	_cam._pos.y += _shake_offset_y;                                                             // カメラシェイクのY軸を適用

	_cam.Process();                                                                             // カメラ処理
}

// 描画処理
void SceneGameMain::Draw() 
{
    int x;
	MATRIX mView = _cam.GetViewMatrix();                                                                                // カメラのView行列を取得

	// 背景
    {
		// ステージごとに描画
		switch(_stageno)                                                                                                // ステージ番号による分岐
        {
            case 1:
            {
                DrawGraph(0, 0, _cgBg2, FALSE);                                                                         // 空
				float mx = _cam._pos.x - _cam._lookat.x;                                                                // カメラの移動量X
				float my = _cam._pos.y - _cam._lookat.y;                                                                // カメラの移動量Y

                //画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算
                for (int i = 0; i < BG_NUM1; i++)
                {
					// 3番目のレイヤーは手前に再描画するのでここではスキップ
					if(i == 3)                                                                                          // 3番目のレイヤーの場合
                    {
						continue;                                                                                       // スキップ
                    }

                   
					MATRIX mScroll = MGetTranslate(VGet(mx, my, 0));                                                    //移動量分の行列を作成し、カメラ行列とかけることで、移動量をキャンセル

                    // 背景のレイヤー(i)が一番手前をmx, myの移動量。奥の方の移動量を小さくする
					int denom = (BG_NUM1 - i);                                                                          // BG_NUM1からiを引いた値
					// 画像が完全に止まってしまうのを防ぐため、denomが0以下にならないようにする
					if(denom <= 0)                                                                                      // denomが0以下の場合
                    {
						denom = 1;                                                                                      // 1に設定
                    }
					mScroll = MMult(mScroll, MGetTranslate(VGet(-mx / denom, -my / denom, 0)));                         // 最後のレイヤーが÷1になるように
                    
					mScroll = MMult(mScroll, mView);                                                                    // カメラ行列とかける
                   
					x = 0;                                                                                              //縦にマップサイズ分だけループ
                    VECTOR world = VGet
                    (
						static_cast<float>(_bg_sky_size_w) / 2,                                                         //  X座標
						static_cast<float>(_bg_sky_size_h) / 2,                                                         //  Y座標
						0.0f                                                                                            // Z座標
                    );                                                                                                  // 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算(空)
                    MyDrawModiGraph(mScroll, world, 1.f, 0.f, _bg_sky_size_w, _bg_sky_size_h, _cgBg1[i]);               // 建物_bgSkySize_w
					x -= _bg_sky_size_w;                                                                                // 画像の幅分移動
                }
                break;
            }
			case 2:                                                                                                     // ステージ2
            {
                DrawGraph(0, 0, _cgBg2, FALSE);                                                                         // 背景
                break;
            }
            case 3:
            {
                DrawGraph(0, 0, _cgBg3, FALSE);                                                                         // 背景
				float mx = _cam._pos.x - _cam._lookat.x;                                                                // カメラの移動量X
				float my = _cam._pos.y - _cam._lookat.y;                                                                // カメラの移動量Y

                //画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算
                for (int i = 0; i < BG_NUM2; i++)
                {
                    //移動量分の行列を作成し、カメラ行列とかけることで、移動量をキャンセル
                    MATRIX mScroll = MGetTranslate(VGet(mx, my, 0));
                    //背景のレイヤー(i)が一番手前をmx, myの移動量。奥の方の移動量を小さくする
                    mScroll = MMult(mScroll, MGetTranslate(VGet(-mx / (BG_NUM2 - i), -my / (BG_NUM2 - i), 0)));         //最後のレイヤーが÷1になるように
                    //カメラ行列とかける
                    mScroll = MMult(mScroll, mView);
                    //縦にマップサイズ分だけループ
                    x = 0;
                    VECTOR world = VGet(static_cast<float>(_bgSize_w) / 2, static_cast<float>(_bgSize_h) / 2, 0.0f);    // 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算(空)
                    MyDrawModiGraph(mScroll, world, 1.f, 0.f, _bgSize_w, _bgSize_h, _cgBg4[i]);                         // 建物
                    x -= _bgSize_w;
                }
                break;
			}
        }
	}

	DrawChara(mView);                                                                                                    // キャラの描画処理

	// ハイジャンプアイコン表示
	if(_JumpIcon != -1 && _player != nullptr)                                                                            // アイコンが有効でプレイヤーが存在する場合
    {
		// ハイジャンプ状態ならアイコンを表示
		if(_player->GetHighJump())                                                                                       // ハイジャンプ状態なら
        {
			DrawGraph(910, 120, _JumpIcon, TRUE);                                                                        // 画面右上にハイジャンプアイコンを表示
        }
    }

	// ステージ1の手前の背景を描画
	if(_stageno == 1 && _cgBg1[3] != -1)                                                                                 // 手前の背景が有効な場合
    {
		float mx = _cam._pos.x - _cam._lookat.x;                                                                         // カメラの移動量X
		float my = _cam._pos.y - _cam._lookat.y;                                                                         // カメラの移動量Y
                                                                                                                         
		MATRIX mScroll = MGetTranslate(VGet(mx, my, 0));                                                                 // 移動量分の行列を作成し、カメラ行列とかけることで、移動量をキャンセル
        int i = 3;
		int denom = (BG_NUM1 - i);                                                                                       // BG_NUM1からiを引いた値
		// 画像が完全に止まってしまうのを防ぐため、denomが0以下にならないようにする
		if(denom <= 0)                                                                                                   // denomが0以下の場合
        {
			denom = 1;                                                                                                   // 1に設定
        }
		mScroll = MMult(mScroll, MGetTranslate(VGet(-mx / denom, -my / denom, 0)));                                      // 最後のレイヤーが÷1になるように
		mScroll = MMult(mScroll, mView);                                                                                 // カメラ行列とかける

		VECTOR world = VGet(static_cast<float>(_bg_sky_size_w) / 2, static_cast<float>(_bg_sky_size_h) / 2, 0.0f);       // 画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算(空)
		MyDrawModiGraph(mScroll, world, 1.f, 0.f, _bg_sky_size_w, _bg_sky_size_h, _cgBg1[3]);                            // 建物
		x -= _bg_sky_size_w;                                                                                             // 画像の幅分移動
    }

	// ゴール描画
	if((_stageno == 1 || _stageno == 2) && _goal && _start == Staging::STAGE_NONE)                                       // ステージ1と2は常に表示
    {
		_goal->Draw(_player, mView);                                                                                     // ゴール描画
    }
    // ステージ3はボス撃破で有効化されたときだけ表示
	if(_stageno == 3 && _goal && _goalActive)                                                                            // ステージ3でゴールが有効な場合
    {
		_goal->Draw(_player, mView);                                                                                     // ゴール描画
    }

	DrawGraph(_menuX, _menuY, _cgMenu, TRUE);                                                                            // メニュー背景描画

	DrawEventBox();                                                                                                      // イベントボックス描画

	// --- ステージ開始時の描画 ---
	switch(_start)                                                                                                       // ステージ開始処理
    {
	    case Staging::STAGE_START:                                                                                       // ステージ開始
        {
	        DrawGraph(0, 0, _cgstageBg, TRUE);                                                                           // ステージ開始背景描画
               // フラッシュ中は同じ画像を加算合成で重ねて明るくする
	        if(_flash_active)                                                                                            // 点滅中なら
            {
	    	    int phase = _flash_timer % _flash_interval;                                                              // 点滅間隔内の現在の位置
	    	    float t = 1.0f - (static_cast<float>(phase) / static_cast<float>(_flash_interval));                      // 0.0～1.0の範囲に正規化
	    	    int addA = static_cast<int>(_flash_alpha_max * t);                                                       // 加算合成のアルファ値を計算
                   
                   // さらに点滅（表示/非表示）の挙動を混ぜる
	    	    if(_flash_visible && addA > 0)                                                                           // 表示状態なら
                {
                    SetDrawBlendMode(DX_BLENDMODE_ADD, addA);                                                            // 加算合成で明るくする
                    DrawGraph(0, 0, _cgstageBg, TRUE);                                                                   // 同じ画像を重ねる
                    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);                                                           // ブレンドモードを戻す
                }
            }
        break;
        }
    }

    // --- 死亡時の上下フェード描画 ---
	if(_deathFadeState != DeathFadeState::DEATH_FADE_NONE)                                                                // フェード中の場合
    {
		int sw = SCREEN_W;                                                                                                // 画面幅
		int sh = SCREEN_H;                                                                                                // 画面高さ
		float t = 0.0f;                                                                                                   // フェード進行度
		// フェード進行度を計算
		if(_deathfadedureation > 0)                                                                                       // フェード時間が有効な場合
        {
			t = static_cast<float>(_deathfedeTimer) / static_cast<float>(_deathfadedureation);                            // フェード進行度を計算
        }
		// 進行度の範囲制限
		if(t < 0.0f)                                                                                                      //　範囲制限
        {
			t = 0.0f;                                                                                                     // 下限
        }

		// 上限
		if(t > 1.0f)                                                                                                      // 範囲制限
        {
			t = 1.0f;                                                                                                     // 上限
        }

		int half = sh / 2;                                                                                                // 画面高さの半分
		int h = 0;                                                                                                        // フェード用の高さ計算変数
		// フェード状態ごとに描画高さを計算
		if(_deathFadeState == DeathFadeState::DEATH_FADE_OUT)                                                             // フェードアウト中
        {
			h = static_cast<int>(half * t + 0.5f);                                                                        // フェードアウト中は中央から上下へ閉じる
        }
		else if(_deathFadeState == DeathFadeState::DEATH_FADE_WAIT)                                                       // 待機中
        {
			h = half;                                                                                                     // フェードアウト完了後は画面中央で固定
        }
		else                                                                                                              // フェードイン中
        {
			h = static_cast<int>(half * (1.0f - t) + 0.5f);                                                               // フェードイン中は中央から上下へ開く
        }
		// 描画
		if(h > 0)                                                                                                         // 描画高さが0より大きい場合
        {
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);                                                                    // ブレンドモードを通常に戻す
			int col = GetColor(0, 0, 0);                                                                                  // 黒色取得
			DrawBox(0, 0, sw, h, col, TRUE);                                                                              // 上側
			DrawBox(0, sh - h, sw, sh, col, TRUE);                                                                        // 下側
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);                                                                    // ブレンドモードを通常に戻す
        }
    }
    _gameMenu->Draw();                                                                                                    // メニュー描画
}



