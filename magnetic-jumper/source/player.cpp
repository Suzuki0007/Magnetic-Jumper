#include "player.h"
#include "gamemain.h"
#include "motiondata.h"
#include "framedata.h"
#include "mydraw.h"
#include "gamepad.h"
#include "kickeffect.h"
#include "dashingeffect.h"
#include <DxLib.h>
#include <cmath>


// コンストラクタ
Player::Player(SceneGameMain* scene) : CharaBase(), _sceneGameMain(scene)
{
	_pos = VGet(0, 0, 0);	// 配置座標
	_rect = { -26, -170, 52,155 }; // 当たり判定矩形
	_maxhp = 3;				// 最大体力
	_jumpnum = 1;			// ジャンプ回数カウント（2段ジャンプ用）
	_hp = _maxhp;				// 初期体力は最大体力と同じ
	_dashing = false;			// ダッシュ中ではない
	_dashCount = 0;				// ダッシュ残りフレーム
	_dashSpeed = 19;			// ダッシュ速度
	_motId = PT_PLAYER_R_STAND;	// モーションID。初期は立ち状態
	_motcnt = 0;				// モーションカウンタ。0から
	_animcnt = 0;				// アニメーションカウンタ。0から
	_hitNoCnt = 0;				// 無敵時間用カウンタ
	_isMagnet = false; // 磁石攻撃を受けていない
	_Magnetcnt = 1; // 初期値
	_kickStep = 0; // キックのステップ管理（0:キック前、1:キック1, 2:キック2, 3:キック3）
	this->_bAttack = false; // 攻撃中ではない
	_Magnetnum = 1; // 初期値
	_canDash = false; // ダッシュ可能フラグ初期化
	_firstLanding = true; // 初回着地フラグ初期化
	_prevStand = 0; // 前フレームのスタンド状態初期化
	_noGravityTimer = 0; // 重力無効タイマー初期化
	_noGravity = false; // 重力無効フラグ初期化
	_isDamageInvincible = false; // 無敵状態中に点滅させるかどうか初期化
	_onLaunchPad = false; // 発射台に乗っているか初期化
	_launchPadCooldown = 0; // 発射台クールタイム初期化
	_highjump = false; // 高くジャンプしていない
	_dirX = 1.0; // X方向の移動量初期化
	_dirY = 0.0; // Y方向の移動量初期化
	_responX = 0; // リスポーン位置X初期化
	_responY = 0; // リスポーン位置Y初期化
	_jumptimer = 10; // ジャンプ時間カウンタ初期化
	_kickjumpdown = false; // キックジャンプで落下中ではない

	_dashElapsed = 0;			// ダッシュ経過時間初期化

	LoadDivGraph("res/192/playermotion_idle(224).png", 41, 41, 1, 224, 224, &_cgChara[PT_PLAYER_STAND]);
	LoadDivGraph("res/192/playermotion_walk(224).png", 24, 24, 1, 224, 224, &_cgChara[PT_PLAYER_WALK]);
	LoadDivGraph("res/192/playermotion_jumpup(224).png", 10, 10, 1, 224, 224, &_cgChara[PT_PLAYER_JUMP_UP]);
	LoadDivGraph("res/192/playermotion_jumpdown(224).png", 13, 13, 1, 224, 224, &_cgChara[PT_PLAYER_JUMP_DOWN]);
	LoadDivGraph("res/192/playermotion_F_damage_red.png", 10, 10, 1, 224, 224, &_cgChara[PT_PLAYER_DAMAGED]);
	LoadDivGraph("res/192/playermotion_dash.png", 20, 20, 1, 224, 224, &_cgChara[PT_PLAYER_DASH]);
	LoadDivGraph("res/192/playermotion_Gkick.png.", 10, 10, 1, 224, 224, &_cgChara[PT_PLAYER_KICK_1]);
	LoadDivGraph("res/192/playermotion_Gkick.png", 10, 10, 1, 192, 192, &_cgChara[PT_PLAYER_KICK_2]);
	LoadDivGraph("res/192/2_playermotion_Gkick_2(192).png", 7, 7, 1, 192, 192, &_cgChara[PT_PLAYER_KICk_3]);

	//サウンドの読み込み
	_seJump = new SoundItemSE("res/se/SE_player_jamp.wav", "jump");
	_seAttack = new SoundItemSE("res/se/SE_player_kick.wav", "attac");
	_seDamage = new SoundItemSE("res/se/SE_player_damage.wav", "damage");
	_seLanding = new SoundItemSE("res/se/SE_player_landing.wav", "landing");
	_seDash = new SoundItemSE("res/se/SE_Dash.mp3", "dash");

	_voiceAttack = new SoundItemOneShot("res/voice/ne-su/Attack.wav", "voice_attack");
	_voiceDamaged = new SoundItemOneShot("res/voice/ne-su/Damage.wav", "voice_damage");
	_voiceJump = new SoundItemOneShot("res/voice/ne-su/Jump.wav", "voice_jump");
	_voiceDash = new SoundItemOneShot("res/voice/ne-su/dash.wav", "voice_dash");
	_voiceAttack2 = new SoundItemOneShot("res/voice/ne-su/PL_Attack2.wav", "voice_attack2");
	_voiceJump2 = new SoundItemOneShot("res/voice/ne-su/PL_jump2.wav", "voice_jump2");
	_voiceDash2 = new SoundItemOneShot("res/voice/ne-su/PL_dash2.wav", "voice_dash2");


	_jumpSEPlayed = false;

	_debugViewCollision = 0;	// デバッグ用の当たり判定表示はオフ
}

// デストラクタ
Player::~Player() 
{

}

// 入力
void Player::Input() 
{
	// 開発用
	if(gPad._trg & PAD_INPUT_4) 
	{	// [a]キーでコリジョン表示切替
		_debugViewCollision = 1 - _debugViewCollision;	// 0と1を入れ替える
	}
}

// 計算
void Player::Process()
{

	if(_hp > _maxhp)
	{
		_hp = _maxhp;  // HPが最大値を超えないようにする
	}

	if(_hp < 0)
	{
		_pos.x = static_cast<float>(_responX);
		_pos.y = static_cast<float>(_responY);
		_hp = _maxhp;
		ChangeMotion(PT_PLAYER_R_STAND);
		ResetLandingFlag();
	}
	if(_isMagnet)                              //引力キック中当たり判定小さくする事によって、壁に当たらなかったりする
	{
		_rect = { -26, -170, 30,30 };
	}
	else
	{
		_rect = { -26, -170, 52,155 };
	}

	if(_kickjumpdown)
	{
		// キー入力があった場合にのみジャンプを発動し、ジャンプ回数を消費する
		if((gPad._trg & PAD_INPUT_1) && _jumpnum > 0)
		{
			_noGravity = false;
			_noGravityTimer = 0;
			_jumpnum--;
			_gravity = -34; // チューニング可能
			if(!_jumpSEPlayed)
			{
				_seJump->Play();
				_jumpSEPlayed = true;
			}
			if(_arrow < 0)
			{
				ChangeMotion(PT_PLAYER_L_JUMP_UP);
			}
			else
			{
				ChangeMotion(PT_PLAYER_R_JUMP_UP);
			}

		}
		// 入力がなければ何もしない（自動で回数を減らさない）
	}


	// 前フレームのスタンド状態を保存
	int prevStand = _prevStand;
	int motChg = -1;

	// --- 変更点: 引力移動中は Player 側の重力・位置更新を行わない ---
	if(!_isMagnet)
	{
		// 通常の重力処理のみ
		if(_useGravity != 0)
		{
			_gravity++;
			_pos.y += _gravity;
		}
	}
	else
	{
		// Magnet 中は物理影響を受けないようにする
		_gravity = 0;
	}
	_stand = 0;

	// 上下の当たり判定（引力中はスキップして重力を0にしておく）
	if(!_isMagnet)
	{
		if(_sceneGameMain->CheckPlayerMove(0, _gravity) != 0)
		{
			if(_gravity > 0)
			{
				_jumpnum = 1; // ジャンプ回数リセット
				_jumptimer = 10; // ジャンプ時間カウンタリセット
				_stand = 1;
				_Magnetnum = 1;
				_canDash = true;
				_kickjumpdown = false; // キックジャンプで落下中フラグをリセット
			}
			_gravity = 0;
		}
	}
	else
	{
		// 引力中は着地扱いにしない（必要なら別途処理）
		_stand = 0;
		_gravity = 0;
	}

	// 動く床着地判定
	if(prevStand == 0 && _stand == 1)
	{
		// 着地SE再生
		_jumpSEPlayed = false; // ジャンプSE再生フラグをリセット
		_seLanding->Play();
		//_hasJumped = false; // ← 追加

		if(_firstLanding)
		{
			_firstLanding = false;
		}
		else
		{
			_isMagnet = false;
			_Magnetnum = 1;
			_noGravity = false;       // 無重力フラグクリア
			_noGravityTimer = 0;      // 無重力タイマークリア
			_highjump = false;        // 高ジャンプ許可クリア（アイコン消える）
			_sceneGameMain->AddLandingEffect(_pos, _arrow, PT_EFFECT_R_LANDING);
		}
	}
	_prevStand = _stand;

	if(_hitNoCnt > 0)
	{
		_hitNoCnt--;
	}



	int useLRMove = 0;
	int moveSpeed = 8;

	switch(_motId)
	{

	case PT_PLAYER_L_KICK_2:
	case PT_PLAYER_R_KICK_2:
	{

	}
	case PT_PLAYER_R_STAND:
	case PT_PLAYER_L_STAND:
	case PT_PLAYER_R_WALK:
	case PT_PLAYER_L_WALK:
	{
		// 通常の地面上の処理（従来通り）
		if(_arrow < 0)
		{
			motChg = PT_PLAYER_L_STAND;
		}
		else
		{
			motChg = PT_PLAYER_R_STAND;
		}
		useLRMove = 1;
		if(gPad._key & PAD_INPUT_LEFT)
		{
			//_seWork->Play();
			motChg = PT_PLAYER_L_WALK;
			_arrow = -1;
		}
		if(gPad._key & PAD_INPUT_RIGHT)
		{
			//_seWork->Play();
			motChg = PT_PLAYER_R_WALK;
			_arrow = 1;
		}
		if(gPad._trg & PAD_INPUT_A)
		{
			if(_stand == 1)
			{
				_jumpnum--;
				_gravity = -23;

				//_hasJumped = true; // ← 追加
				if(!_jumpSEPlayed)
				{
					PlayJumpVoice();
					_seJump->Play();
					_jumpSEPlayed = true; // ジャンプSE再生フラグをセット
				}
				if(_arrow < 0)
				{
					motChg = PT_PLAYER_L_JUMP_UP;
				}
				else
				{
					motChg = PT_PLAYER_R_JUMP_UP;
				}
			}
		}
		if(_gravity > 0)
		{
			if(_arrow < 0)
			{
				motChg = PT_PLAYER_L_JUMP_DOWN;
			}
			else
			{
				motChg = PT_PLAYER_R_JUMP_DOWN;
			}
		}

		if(!_dashing && _canDash && (gPad._trg & PAD_INPUT_6))
		{
			int dashMove = _arrow * _dashSpeed;
			int beforeX = static_cast<int>(_pos.x);
			_pos.x = static_cast<float>(beforeX + dashMove);
			int hit = _sceneGameMain->CheckPlayerMove(0, 0);
			_pos.x = static_cast<float>(beforeX);
			if(hit == 0)
			{
				_dashing = true;
				_dashCount = 15;
				_canDash = false;
				GetPos();
				PlayDashVoice();
				_seDash->Play(); // ダッシュSE再生
				if(_arrow < 0)
				{
					motChg = PT_PLAYER_L_DASH;
				}
				else
				{
					motChg = PT_PLAYER_R_DASH;
				}
			}
		}
		if(_dashing)
		{
			int dashMove = _arrow * _dashSpeed;
			int beforeX = static_cast<int>(_pos.x);
			_pos.x = static_cast<float>(beforeX + dashMove);
			int hit = _sceneGameMain->CheckPlayerMove(dashMove, 0);
			if(hit)
			{
				if(_arrow < 0)
				{
					ChangeMotion(PT_PLAYER_L_STAND);
				}
				else
				{
					ChangeMotion(PT_PLAYER_R_STAND);
				}
				_dashing = false;
			}
			_dashCount--;
			if(_dashCount <= 0)
			{
				if(_arrow < 0)
				{
					ChangeMotion(PT_PLAYER_L_STAND);
				}
				else
				{
					ChangeMotion(PT_PLAYER_R_STAND);
				}
				_dashing = false;
			}
		}
		break;
	}
	case PT_PLAYER_L_KICK_1:
	case PT_PLAYER_R_KICK_1:
	{
		motChg = -1;
		break;
	}
	case PT_PLAYER_L_KICK_3:
	case PT_PLAYER_R_KICK_3:
	{
		motChg = -1;
		break;
	}
	case PT_PLAYER_L_DAMAGED:
	case PT_PLAYER_R_DAMAGED:
	{
		motChg = -1;
		break;
	}
	case PT_PLAYER_L_JUMP_UP:
	case PT_PLAYER_R_JUMP_UP:
	{
		useLRMove = 1;
		// 空中でも左右キーで向きを変える
		if(gPad._key & PAD_INPUT_LEFT)
		{
			_arrow = -1;
			motChg = PT_PLAYER_L_JUMP_UP;
		}
		if(gPad._key & PAD_INPUT_RIGHT
			) {
			_arrow = 1;
			motChg = PT_PLAYER_R_JUMP_UP;
		}
		if(_gravity >= 0)
		{
			if(_arrow < 0)
			{
				motChg = PT_PLAYER_L_JUMP_DOWN;
			}
			else
			{
				motChg = PT_PLAYER_R_JUMP_DOWN;
			}
		}
		if(!_dashing && _canDash && (gPad._trg & PAD_INPUT_6))
		{
			int dashMove = _arrow * _dashSpeed;
			int beforeX = static_cast<int>(_pos.x);
			_pos.x = static_cast<float>(beforeX + dashMove);
			int hit = _sceneGameMain->CheckPlayerMove(0, 0);
			_pos.x = static_cast<float>(beforeX);
			if(hit == 0)
			{
				_dashing = true;
				_dashCount = 15;
				_canDash = false;
				GetPos();
				PlayDashVoice();
				_seDash->Play(); // ダッシュSE再生
				if(_arrow < 0)
				{
					motChg = PT_PLAYER_L_DASH;
				}
				else
				{
					motChg = PT_PLAYER_R_DASH;
				}
			}
		}
		if(_dashing)
		{
			int dashMove = _arrow * _dashSpeed;
			int beforeX = static_cast<int>(_pos.x);
			_pos.x = static_cast<float>(beforeX + dashMove);
			int hit = _sceneGameMain->CheckPlayerMove(dashMove, 0);
			if(hit)
			{
				_dashing = false;
			}
			_dashCount--;
			if(_dashCount <= 0)
			{
				_dashing = false;
			}
		}
		break;
	}
	case PT_PLAYER_L_JUMP_DOWN:
	case PT_PLAYER_R_JUMP_DOWN:
	{
		useLRMove = 1;
		// 空中でも左右キーで向きを変える
		if(gPad._key & PAD_INPUT_LEFT)
		{
			_arrow = -1;
			motChg = PT_PLAYER_L_JUMP_DOWN;
		}
		if(gPad._key & PAD_INPUT_RIGHT)
		{
			_arrow = 1;
			motChg = PT_PLAYER_R_JUMP_DOWN;
		}
		if(_stand != 0)
		{

			if(_arrow < 0)
			{
				motChg = PT_PLAYER_L_STAND;
			}
			else
			{
				motChg = PT_PLAYER_R_STAND;
			}
		}
		if(!_dashing && _canDash && (gPad._trg & PAD_INPUT_6))
		{
			int dashMove = _arrow * _dashSpeed;
			int beforeX = static_cast<int>(_pos.x);
			_pos.x = static_cast<float>(beforeX + dashMove);
			int hit = _sceneGameMain->CheckPlayerMove(0, 0);
			_pos.x = static_cast<float>(beforeX);
			if(hit == 0)
			{
				_dashing = true;
				_dashCount = 15;
				_canDash = false;
				GetPos();
				PlayDashVoice();
				_seDash->Play(); // ダッシュSE再生
				if(_arrow < 0)
				{
					motChg = PT_PLAYER_L_DASH;
				}
				else
				{
					motChg = PT_PLAYER_R_DASH;
				}
			}
		}

		if(_dashing)
		{
			int dashMove = _arrow * _dashSpeed;
			int beforeX = static_cast<int>(_pos.x);
			_pos.x = static_cast<float>(beforeX + dashMove);
			//SetX(beforeX + dashMove);
			int hit = _sceneGameMain->CheckPlayerMove(dashMove, 0);
			if(hit)
			{
				_dashing = false;
			}
			_dashCount--;
			if(_dashCount <= 0)
			{
				_dashing = false;
			}
		}



		if(_kickjumpdown == false)
		{
			// 通常の二段ジャンプ処理（従来）
			_jumptimer--;
			if(gPad._trg & PAD_INPUT_1 && _jumpnum > 0 && _jumptimer > 0)
			{
				_noGravity = false;
				_jumpnum--;
				_gravity = -23; // チューニング可能
				_highjump = false;
				if(!_jumpSEPlayed)
				{
					_seJump->Play();
					_jumpSEPlayed = true;
				}
				if(_arrow < 0)
				{
					motChg = PT_PLAYER_L_JUMP_UP;
				}
				else
				{
					motChg = PT_PLAYER_R_JUMP_UP;
				}
			}
		}

		break;
	}
	case PT_PLAYER_L_DASH:
	case PT_PLAYER_R_DASH:
	{
		if(_dashing)
		{
			// ダッシュ中はPAD_INPUT_6を押しても何もしない
		}
		else if(!_dashing && _canDash && (gPad._trg & PAD_INPUT_6))
		{
			_dashing = true;
			_dashCount = 15;
			_canDash = false;
			GetPos();
			PlayDashVoice();
			_seDash->Play(); // ダッシュSE再生
			if(_arrow < 0)
			{
				motChg = PT_PLAYER_L_DASH;
			}
			else
			{
				motChg = PT_PLAYER_R_DASH;
			}
		}
		if(_dashing)
		{
			int dashMove = _arrow * _dashSpeed;
			int beforeX = static_cast<int>(_pos.x);
			_pos.x = static_cast<float>(beforeX + dashMove);
			int hit = _sceneGameMain->CheckPlayerMove(dashMove, 0);
			if(hit)
			{
				if(_arrow < 0)
				{
					ChangeMotion(PT_PLAYER_L_STAND);
				}
				else
				{
					ChangeMotion(PT_PLAYER_R_STAND);
				}
				_dashing = false;
			}
			_dashCount--;
			if(_dashCount <= 0)
			{
				if(_arrow < 0)
				{
					ChangeMotion(PT_PLAYER_L_STAND);
				}
				else
				{
					ChangeMotion(PT_PLAYER_R_STAND);
				}
				_dashing = false;
			}
		}
		break;
	}
	}
	// 発射台クールタイム減算
	if(_launchPadCooldown > 0)
	{
		_launchPadCooldown--;
	}

	if(_noGravityTimer > 0 && _noGravity)
	{
		_noGravityTimer--;
		_gravity = 1;
	}


	// --- 変更点: 引力中は左右入力で位置を直接移動させない ---
	if(useLRMove != 0 && !_isMagnet)
	{
		int mx = 0;
		if(gPad._key & PAD_INPUT_LEFT)
		{
			mx = -moveSpeed;
		}
		if(gPad._key & PAD_INPUT_RIGHT)
		{
			mx = moveSpeed;
		}
		_pos.x += mx;

		int backup_hh = _rect.h;
		_rect.h -= 4;
		_sceneGameMain->CheckPlayerMove(mx, 0);
		_rect.h = backup_hh;
	}

	if(motChg == -1 || motChg == _motId)
	{
		int mx = tblMotion[_motId].item[_motcnt].mx;
		int my = tblMotion[_motId].item[_motcnt].my;

		// --- 変更点: 引力中はモーション由来の移動を適用しない（SceneGameMain が移動を担当する） ---
		if(!_isMagnet)
		{
			_pos.x += mx;
			_pos.y += my;
			_sceneGameMain->CheckPlayerMove(mx, my);
		}

		_animcnt++;
		if(tblMotion[_motId].item[_motcnt].frameCnt <= _animcnt)
		{
			_motcnt++;
			_animcnt = 0;
			int loop = 1;
			while(loop == 1)
			{
				switch(tblMotion[_motId].item[_motcnt].frameId)
				{
				case CHARA_MOTION_CMD_LOOP:
				{
					int motionIndex = tblMotion[_motId].item[_motcnt].frameCnt;
					_motcnt = motionIndex;
					break;
				}
				case CHARA_MOTION_CMD_MOTION:
				{
					int motionId = tblMotion[_motId].item[_motcnt].frameCnt;
					ChangeMotion(motionId);
					loop = 0;
					break;
				}
				case CHARA_MOTION_CMD_DASHEFFECT:
				{

					if(_stand == 1)
					{
						int chrId = tblMotion[_motId].item[_motcnt].frameCnt;
						int sub_x = tblMotion[_motId].item[_motcnt].mx;
						int sub_y = tblMotion[_motId].item[_motcnt].my;
						_sceneGameMain->AddDashEffect(
							VGet(static_cast<float>(_pos.x + sub_x), static_cast<float>(_pos.y + sub_y), 0.0f),
							_arrow,
							chrId
						);
					}
					_motcnt++;
					break;
				}
				case CHARA_MOTION_CMD_JUMPEFFECT:
				{
					int chrId = tblMotion[_motId].item[_motcnt].frameCnt;
					int sub_x = tblMotion[_motId].item[_motcnt].mx;
					int sub_y = tblMotion[_motId].item[_motcnt].my;
					_sceneGameMain->AddJumpEffect(
						VGet(static_cast<float>(_pos.x + sub_x), static_cast<float>(_pos.y + sub_y), 0.0f),
						_arrow,
						chrId
					);
					_motcnt++;
					break;
				}
				case CHARA_MOTION_CMD_DAMAGEEFFECT:
				{
					int chrId = tblMotion[_motId].item[_motcnt].frameCnt;
					int sub_x = tblMotion[_motId].item[_motcnt].mx;
					int sub_y = tblMotion[_motId].item[_motcnt].my;
					_sceneGameMain->AddDamageEffect(
						VGet(static_cast<float>(_pos.x + sub_x), static_cast<float>(_pos.y + sub_y), 0.0f),
						chrId
					);
					_motcnt++;
					break;
				}
				case CHARA_MOTION_CMD_DASHINGEFFECT:
				{
					int chrId = tblMotion[_motId].item[_motcnt].frameCnt;
					int sub_x = tblMotion[_motId].item[_motcnt].mx;
					int sub_y = tblMotion[_motId].item[_motcnt].my;
					// プレイヤーの移動ベクトルを使って方向を決める（直前フレームとの差分）
					float dx = _pos.x - _posPre.x;
					float dy = _pos.y - _posPre.y;
					// 差分がほとんどゼロなら既存の方向ベクトルを使う
					if(std::fabs(dx) < 1e-6f && std::fabs(dy) < 1e-6f)
					{
						dx = _dirX;
						dy = _dirY;
					}
					// 正規化
					float len = std::sqrt(dx * dx + dy * dy);
					if(len > 1e-6f)
					{
						dx /= len;
						dy /= len;
					}
					if(dx != 0.0f || dy != 0.0f)
					{
						DashingEffect* dashingeffect = new DashingEffect();
						dashingeffect->SetPos(VGet(static_cast<float>(_pos.x + sub_x), static_cast<float>(_pos.y + sub_y), 0.0f));
						dashingeffect->SetDirection(dx, dy); // 正規化済みベクトルを渡す
						dashingeffect->SetUse(true);
						_sceneGameMain->AddDashingEffect(dashingeffect);
					}
					_motcnt++;
					break;
				}
				case CHARA_MOTION_CMD_KICKEFFECT:
				{
					int chrId = tblMotion[_motId].item[_motcnt].frameCnt;
					int sub_x = tblMotion[_motId].item[_motcnt].mx;
					int sub_y = tblMotion[_motId].item[_motcnt].my;
					if(_dirX != 0.0f || _dirY != 0.0f)
					{
						KickEffect* kickeffect = new KickEffect();
						kickeffect->SetPos(VGet(static_cast<float>(_pos.x + sub_x), static_cast<float>(_pos.y + sub_y), 0.0f));
						kickeffect->SetDirection(_dirX, _dirY);
						kickeffect->SetUse(true);
						_sceneGameMain->AddKickEffect(kickeffect);
					}
					_motcnt++;
					break;
				}
				case CHARA_MOTION_CMD_SE:
				{
					if(tblMotion[_motId].item[_motcnt].frameCnt == PLAYER_SE_JUMP)
					{
						if(!_jumpSEPlayed)
						{
							_jumpSEPlayed = true; // ジャンプSE再生フラグをセット
							_seJump->Play();
						}
					}
					else if(tblMotion[_motId].item[_motcnt].frameCnt == PLAYER_SE_KICK)
					{
						_seAttack->Play();
					}
					else if(tblMotion[_motId].item[_motcnt].frameCnt == PLAYER_SE_DAMAGED)
					{
						_seDamage->Play();
					}
					else if(tblMotion[_motId].item[_motcnt].frameCnt == PLAYER_SE_DASH)
					{
						_seDash->Play();
					}
					_motcnt++;
					break;
				}
				case CHARA_MOTION_CMD_VOICE:
				{
					int motion = tblMotion[_motId].item[_motcnt].frameCnt;
					switch(motion)
					{
					case PLAYER_VOICE_JUMP:
					{
						PlayJumpVoice();
						// ジャンプの声
						break;
					}
					case PLAYER_VOICE_DAMAGED:
					{
						_voiceDamaged->Play();
						// ダメージの声
						break;
					}
					case PLAYER_VOICE_ATTACK:
					{
						PlayAttackVoice();
						// 攻撃の声
						break;
					}
					break;
					}
				}
				default:
				{
					loop = 0;
				}
				}
			}
		}
	}

	if(motChg != -1 && motChg != _motId)
	{
		ChangeMotion(motChg);
	}
	_posPre = _pos;

	// 前フレームの磁力状態を覚えるstatic変数を使い、磁力攻撃が「終了した瞬間」に方向をリセットする
	static bool s_prevIsMagnet = false;
	if(s_prevIsMagnet && !_isMagnet)
	{
		// 引力キック（磁力移動）が終わったタイミングでデフォルト方向に戻す
		_dirX = 1.0f; // ←毎フレームリセットしておく（終了時に一度だけでも安全)
		_dirY = 0.0f;
	}
	s_prevIsMagnet = _isMagnet;
}

void Player::RLaunchPadDash()
{
	if(_launchPadCooldown == 0)
	{
		_arrow = 1; // 右向きに強制
		int dashMove = _arrow * _dashSpeed;
		int beforeX = static_cast<int>(_pos.x);
		_pos.x = static_cast<float>(beforeX + dashMove);
		int hit = _sceneGameMain->CheckPlayerMove(0, 0);
		_pos.x = static_cast<float>(beforeX);
		if(hit == 0)
		{
			_gravity = -16; // 重力リセット
			_dashing = true;
			_dashCount = 30;
			_canDash = false;
			GetPos();
			_seDash->Play(); // ダッシュSE再生
			ChangeMotion(PT_PLAYER_R_DASH); // 左向きダッシュモーション
			_launchPadCooldown = 30; // 発射台クールタイムを30フレームに設定
		}
	}
}

void Player::LLaunchPadDash()
{
	if(_launchPadCooldown == 0)
	{
		_arrow = -1; // 左向き
		int dashMove = _arrow * _dashSpeed;
		int beforeX = static_cast<int>(_pos.x);
		_pos.x = static_cast<float>(beforeX + dashMove);
		int hit = _sceneGameMain->CheckPlayerMove(0, 0);
		_pos.x = static_cast<float>(beforeX);
		if(hit == 0)
		{
			_gravity = -16; // 重力リセット
			_dashing = true;
			_dashCount = 30;
			_canDash = false;
			GetPos();
			_seDash->Play(); // ダッシュSE再生
			ChangeMotion(PT_PLAYER_L_DASH); // 左向きダッシュモーション
			_launchPadCooldown = 30; // クールタイム
		}
	}
}

void Player::SetDamage()
{
	if(_hitNoCnt > 0) return;

	// HP減少処理を追加
	_isDamageInvincible = true;
	SetHP(GetHP() - 1);

	if(_arrow < 0)
	{
		ChangeMotion(PT_PLAYER_L_DAMAGED);
	}
	else
	{
		ChangeMotion(PT_PLAYER_R_DAMAGED);
	}
}

void Player::ResetLandingFlag()
{
	_firstLanding = true;
	_prevStand = 1;
	_stand = 1;
	_seLanding->Stop();
}

void Player::SetToStandMotion() 
{
	if(_arrow < 0)
	{
		ChangeMotion(PT_PLAYER_L_STAND);
	}
	else
	{
		ChangeMotion(PT_PLAYER_R_STAND);
	}
}

void Player::SavePrevPos()
{
	// 前フレーム位置を保存
	_posPre = _pos;
}

void Player::RestorePrevPos()
{
	// 保存位置に戻す
	_pos = _posPre;
	// _pos を内部の X/Y に反映（GetX/GetY を使っているコードに合わせる）
	SetX(static_cast<int>(_pos.x));
	SetY(static_cast<int>(_pos.y));
	// 速度や落下フラグをリセットしたければここで行う
	_noGravity = false;
	// 例: 水平/垂直の速度が別管理ならそれらも 0 にする
}

void Player::RespawnAtSaved()
{
	// Player クラス内で保持しているリスポーン座標へ移動
	SetPos(VGet(static_cast<float>(_responX), static_cast<float>(_responY), 0.0f));
}

// 描画
void Player::Draw(MATRIX mView)
{
    // Player自身のみ描画
    int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);
    int cgId = tblFrame[frameId].cgId;
    int x, y;
    if(tblMotion[_motId].mirror_lr == 1)
    {
        x = static_cast<int>(_pos.x) - tblFrame[frameId].cx;
        y = static_cast<int>(_pos.y) - tblFrame[frameId].cy;
        VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);
        world.x += tblFrame[frameId].w / 2;
        world.y += tblFrame[frameId].h / 2;
        MyDrawModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgChara[cgId]);
    }
    else
    {
        x = static_cast<int>(_pos.x) - (tblFrame[frameId].w - tblFrame[frameId].cx);
        y = static_cast<int>(_pos.y) - tblFrame[frameId].cy;
        VECTOR world = VGet(static_cast<float>(x), static_cast<float>(y), 0.0f);
        world.x += tblFrame[frameId].w / 2;
        world.y += tblFrame[frameId].h / 2;
        MyDrawTurnModiGraph(mView, world, 1.f, 0.f, tblFrame[frameId].w, tblFrame[frameId].h, _cgChara[cgId]);
    }

    if(_debugViewCollision != 0) 
    {
        // Playerの当たり判定描画
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
        {
            MYRECT rc = GetHitRectFromChara(); // プレイヤーのみ
            MyDrawBox(mView, rc.x, rc.y, rc.x + rc.w, rc.y + rc.h, GetColor(0, 255, 0), TRUE);
        }
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

        // モーション側の当たり判定描画
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
        {
            int tblColor[] = 
            {
                0,
                static_cast<int>(GetColor(255,0,0)),
                static_cast<int>(GetColor(0,0,255)),
                static_cast<int>(GetColor(255,0,255)),
            };
            int frameId = SearchFrame(tblMotion[_motId].item[_motcnt].frameId);
            for(int ii = 0; ii < CHARA_HITRECT_NUM; ii++)
            {
                int type = tblFrame[frameId].hit[ii].type;
                if(type != PLAYER_HITRECT_TYPE_NONE) 
                {
                    MYRECT rc = GetHitRectFromFrame(
                    frameId,
                    ii,
                    static_cast<int>(_pos.x), 
                    static_cast<int>(_pos.y), 
                    tblMotion[_motId].mirror_lr
                    );
                    MyDrawBox(mView, rc.x, rc.y, rc.x + rc.w, rc.y + rc.h, tblColor[type], TRUE);
                }
            }
        }
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    }

	//DrawFormatString(40, 40, GetColor(255, 255, 0), "Sitem: %d", _num);
}

void Player::PlayRandomVoice2in5(SoundItemOneShot* v1, SoundItemOneShot* v2)
{
	// 5分の2は再生しない（0,1,2 のときのみ再生 = 3/5 再生）
	if(GetRand(4) >= 3)
	{
		return;
	}
	// 再生する場合 2種類から選択（v2 が存在すれば 50%）
	SoundItemOneShot* sel = v1;
	if(v2 && GetRand(1) == 1)
	{
		sel = v2;
	}
	if(sel)
	{
		sel->Play();
	}
}

void Player::PlayJumpVoice()
{
	PlayRandomVoice2in5(_voiceJump, _voiceJump2);
}

void Player::PlayDashVoice()
{
	PlayRandomVoice2in5(_voiceDash, _voiceDash2);
}

void Player::PlayAttackVoice()
{
	PlayRandomVoice2in5(_voiceAttack, _voiceAttack2);
}

void Player::StopDash()
{
	// 実際にダッシュ処理で使われているフラグを両方リセット
	_dashing = false;
	_dashCount = 0;
}