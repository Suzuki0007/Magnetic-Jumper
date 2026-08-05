#include "scenegamemain.h"
#include "gamemain.h"
#include "Player.h"
#include "dfloor.h"
#include "item.h"
#include "Enemy.h"
#include "goal.h"
#include "bossbase.h"

// キャラが移動可能か、当たり判定
// mx, my はキャラの移動方向
// 当たり判定でヒットしたら1を、していなければ0を返す
int SceneGameMain::CheckPlayerMove(int mx, int my)
{
    int hit = 0;
    if(_player == nullptr || _mapData == nullptr) return hit;

    // プレイヤーの当たり矩形を取得（現在位置）
    MYRECT rc = _player->GetHitRectFromChara();

    // まず、移動先がワールド内かチェックする（ワールド外なら移動をブロック）
    int shiftedX = static_cast<int>(rc.x) + static_cast<int>(mx);
    int shiftedY = static_cast<int>(rc.y) + static_cast<int>(my);
    int rw = static_cast<int>(rc.w);
    int rh = static_cast<int>(rc.h);
    int worldW = _mapData->GetWorldSizeW();
    int worldH = _mapData->GetWorldSizeH();

    // IsHitBox が 0 を返すとワールド外
    if(IsHitBox(shiftedX, shiftedY, rw, rh, 0, 0, worldW, worldH) == 0)
    {
        // ワールド外に出る移動は「当たりあり」としてブロックする（呼び出し側で位置を戻す想定）
        return 1;
    }

    // マップ衝突判定（既存ロジック）
    MapData::HITSLIDE hitSlide;
    hitSlide = _mapData->IsHitBox(
        static_cast<int>(rc.x),
        static_cast<int>(rc.y),
        static_cast<int>(rc.w),
        static_cast<int>(rc.h),
        static_cast<int>(mx),
        static_cast<int>(my)
    );
    if(hitSlide.hit != 0)
    {
        // 当たったので、位置を動かす
        _player->SetX(static_cast<int>(_player->GetX() + hitSlide.slide_x));
        _player->SetY(static_cast<int>(_player->GetY() + hitSlide.slide_y));
        hit = 1;
    }

    return hit;
}

void SceneGameMain::PushOutPlayerFromDfloor(Player* player, Dfloor* dfloor)
{
    if(!player || !dfloor || !_mapData) return;

    if(!dfloor->GetIsDamage()) return;

    // 当たり矩形と中心を計算
    MYRECT prc = player->GetHitRectFromChara();
    MYRECT drc = dfloor->GetHitRectFromChara();

    float pcx = prc.x + prc.w * 0.5f;
    float pcy = prc.y + prc.h * 0.5f;
    float dcx = drc.x + drc.w * 0.5f;
    float dcy = drc.y + drc.h * 0.5f;

    float dx = pcx - dcx;
    float dy = pcy - dcy;
    float len = std::sqrt(dx * dx + dy * dy);
    if(len < 1e-4f)
    {
        // 中心がほぼ一致する場合は左右へ押す（プレイヤー向きに依存）
        dx = (player->GetArrow() < 0) ? -1.0f : 1.0f;
        dy = -0.2f;
        len = std::sqrt(dx * dx + dy * dy);
    }
    dx /= len;
    dy /= len;

    // 押し出し量（ピクセル）：調整可
    const int kPushDistance = 48;
    int moveX = static_cast<int>(dx * kPushDistance);
    int moveY = static_cast<int>(dy * kPushDistance);

    // MapData の IsHitBox で衝突を確認し、slide を適用（CheckPlayerMove と同様）
    MapData::HITSLIDE hitSlide = _mapData->IsHitBox(
        static_cast<int>(prc.x),
        static_cast<int>(prc.y),
        static_cast<int>(prc.w),
        static_cast<int>(prc.h),
        moveX,
        moveY
    );

    if(hitSlide.hit != 0)
    {
        // 衝突があれば slide 値を適用して安全に移動
        player->SetX(static_cast<int>(player->GetX() + hitSlide.slide_x));
        player->SetY(static_cast<int>(player->GetY() + hitSlide.slide_y));
    }
    else
    {
        // 衝突なしならそのまま移動
        player->SetX(static_cast<int>(player->GetX() + moveX));
        player->SetY(static_cast<int>(player->GetY() + moveY));
    }
}

void SceneGameMain::HitDamageChip()
{
    if(_player->GetHitNoCnt() > 0)
    {
        return; // 無敵時間中は何もしない
    }

    // プレイヤーが乗っているマップチップ情報を表示
    if(_player != nullptr && _mapData != nullptr)
    {
        // プレイヤーの座標（足元）
        int px = static_cast<int>(_player->GetX());
        int py = static_cast<int>(_player->GetY()); // 足元Y座標
        int tileSize = _mapData->GetTileSize();
        int tileX = px / tileSize;
        int tileY = py / tileSize;
        int chipNo = _mapData->CheckHitMapChip(tileX, tileY); // chipNoを定義

        //3番チップならダメージ

        if(chipNo == 3)
        {
            _player->SetDamage();
            _player->SetHitNoCnt(120); // 無敵時間
        }


        // 5番チップなら床を消す
        if(chipNo == 5)
        {
            bool alreadyRegistered = false;
            for(const auto& d : _delayedChipErase)
            {
                if(d.x == tileX && d.y == tileY) { alreadyRegistered = true; break; }
            }
            if(!alreadyRegistered)
            {
                _delayedChipErase.push_back({ tileX, tileY, 0, chipNo });
            }
        }
    }
}

void SceneGameMain::HitCheckPlayerLaunchPad(Player* player, LaunchPad* launchPad) const
{
    if(!player || !launchPad) return;
    // クールタイム中は判定しない
    if(player->GetLaunchPadCooldown() > 0) return;
    // プレイヤーと発射台の当たり判定
    int px = static_cast<int>(player->GetX());
    int py = static_cast<int>(player->GetY());
    int pw = player->GetHW();
    int ph = player->GetHH();

    int arrow = launchPad->GetArrow();
    switch(arrow)
    {
    case UP_LAUNCH_PAD:
    {
        int lx = static_cast<int>(launchPad->GetX());
        int ly = static_cast<int>(launchPad->GetY() + launchPad->GetHY() + 150);
        int lw = launchPad->GetHW();
        int lh = launchPad->GetHH();

        if(IsHitBox(px, py, pw, ph, lx, ly, lw, lh))
        {
            player->SetGravity(-38);
            // クールタイムをセット（3秒=180フレーム）
            player->SetLaunchPadCooldown(20);
            if(player->GetArrow() < 0)
            {
                player->ChangeMotion(PT_PLAYER_L_JUMP_UP);
            }
            else
            {
                player->ChangeMotion(PT_PLAYER_R_JUMP_UP);
            }
            // 見た目用アニメを1周だけ発動
            launchPad->OnTriggered();
        }
        break;
    }
    case DOWN_LAUNCH_PAD:
    {
        int lx = static_cast<int>(launchPad->GetX());
        int ly = static_cast<int>(launchPad->GetY() + launchPad->GetHY() + 150);
        int lw = launchPad->GetHW();
        int lh = launchPad->GetHH() / 8;
        if(IsHitBox(px, py, pw, ph, lx, ly, lw, lh))
        {
            player->SetGravity(24);
            // クールタイムをセット（3秒=180フレーム）
            player->SetLaunchPadCooldown(20);
            if(player->GetArrow() < 0)
            {
                player->ChangeMotion(PT_PLAYER_L_JUMP_UP);
            }
            else
            {
                player->ChangeMotion(PT_PLAYER_R_JUMP_UP);
            }
            launchPad->OnTriggered();
        }
        break;
    }
    case LEFT_LAUNCH_PAD:
    {
        int lx = static_cast<int>(launchPad->GetX());
        int ly = static_cast<int>(launchPad->GetY()) + 180;
        int lw = launchPad->GetHW();
        int lh = launchPad->GetHH() / 8;
        if(IsHitBox(px, py, pw, ph, lx, ly, lw, lh))
        {
            player->LLaunchPadDash(); // ←ダッシュ処理を呼ぶ
            player->SetLaunchPadCooldown(20);
            launchPad->OnTriggered();
        }

        break;
    }
    case RIGHT_LAUNCH_PAD:
    {
        int lx = static_cast<int>(launchPad->GetX());
        int ly = static_cast<int>(launchPad->GetY()) + 180; // 180ピクセル下にずらす
        int lw = launchPad->GetHW();
        int lh = launchPad->GetHH();
        if(IsHitBox(px, py, pw, ph, lx, ly, lw, lh))
        {
            player->RLaunchPadDash(); // ←ダッシュ処理を呼ぶ
            player->SetLaunchPadCooldown(20);
            launchPad->OnTriggered();
        }
        break;
    }
    }
}


void SceneGameMain::HitCheckPlayerEnemyBase(Player* player, EnemyBase* enemyBase) const
{
    if(!player || !enemyBase) return;

    // 基点差吸収：双方 GetHitRectFromChara() を使う
    MYRECT prc = player->GetHitRectFromChara();
    MYRECT irc = enemyBase->GetHitRectFromChara();

    if(IsHitBox(prc.x, prc.y, prc.w, prc.h,
        irc.x, irc.y, irc.w, irc.h) != 0)
    {
        // 当たり判定がヒットした場合の処理
        if(player->GetHitNoCnt() > 0) return;
        player->SetDamage();
        player->SetHitNoCnt(60); // 無敵時間120フレーム
    }
}

void SceneGameMain::HitCheckPlayerBossBase(Player* player, BossBase* bossBase) const
{
    if(!player || !bossBase) return;

    // 基点差吸収：双方 GetHitRectFromChara() を使う
    MYRECT prc = player->GetHitRectFromChara();
    MYRECT irc = bossBase->GetHitRectFromChara();

    if(IsHitBox(prc.x, prc.y, prc.w, prc.h,
        irc.x, irc.y, irc.w, irc.h) != 0)
    {
        // 当たり判定がヒットした場合の処理
        if(player->GetHitNoCnt() > 0) return;
        player->SetDamage();
        player->SetHitNoCnt(60); // 無敵時間120フレーム
    }
}

bool SceneGameMain::CheckBulletMapCollision(Bullet* bullet, float mx, float my) const
{
    MYRECT rc = bullet->GetHitRectFromChara();
    MapData::HITSLIDE hitSlide = _mapData->IsHitBox(
        static_cast<int>(rc.x),
        static_cast<int>(rc.y),
        static_cast<int>(rc.w),
        static_cast<int>(rc.h),
        static_cast<int>(mx),
        static_cast<int>(my)
    );
    if(hitSlide.hit != 0)
    {
        bullet->SetUse(false); // 弾を消す
        return true; // 衝突した
    }
    return false; // 衝突していない
}

void SceneGameMain::HitCheckPlayerItem(Player* player, Item* item) const
{
    if(!player || !item) return;
    if(!item->GetUse()) return;      // 非表示・非使用アイテムは無視
    if(item->GetHP() <= 0) return;

    // 基点差吸収：双方 GetHitRectFromChara() を使う
    MYRECT prc = player->GetHitRectFromChara();
    MYRECT irc = item->GetHitRectFromChara();

    if(IsHitBox(prc.x, prc.y, prc.w, prc.h,
        irc.x, irc.y, irc.w, irc.h) != 0)
    {
        // プレイヤーのHPを「1」にセット（増加ではなく指定値）
        player->SetHP(player->GetHP() + 1);

        // プレイヤーの現在のモーションを見て、止まっている（立ちモーション）なら効果音を鳴らない
        int motId = player->GetMotId();
        bool isStanding = (motId == PT_PLAYER_R_STAND || motId == PT_PLAYER_L_STAND);

        // アイテム側で消滅・復活タイマーを開始。効果音は OnPicked の引数で制御。
        item->OnPicked(!isStanding);
    }
}

void SceneGameMain::HitCheckPlayerSitem(Player* player, Sitem* sitem) // ← const を削除
{
    if(!player || !sitem) return;
    if(sitem->GetHP() <= 0) return;

    MYRECT prc = player->GetHitRectFromChara();
    MYRECT src = sitem->GetHitRectFromChara();

    if(IsHitBox(prc.x, prc.y, prc.w, prc.h,
        src.x, src.y, src.w, src.h) != 0)
    {
        _sitemse->Stop();
        _sitemse->Play();
        int effectMot = PT_EFFECT_ALL_SITEM;
        AddSitemEffect(VGet(sitem->GetX(), sitem->GetY(), 0.0f), effectMot);
        sitem->SetHP(0); // アイテムを消す
        _player->SetNum(_player->GetNum() + 1); // プレイヤーのアイテム数を増やす
    }

}

void SceneGameMain::HitCheckPlayerDfloor(Player* player, Dfloor* dfloor) const
{
    if(!player || !dfloor) return;

    // ダメージ床が当たり無効なら無視
    if(!dfloor->GetIsDamage()) return;

    MYRECT prc = player->GetHitRectFromChara();
    MYRECT drc = dfloor->GetHitRectFromChara();

    if(IsHitBox(prc.x, prc.y, prc.w, prc.h,
        drc.x, drc.y, drc.w, drc.h) != 0)
    {
        if(player->GetHitNoCnt() > 0) return;
        player->SetDamage();
        player->SetHitNoCnt(60);
    }
}

void SceneGameMain::HitCheckPlayerCheckpoint(Player* player, CheckPoint* checkpoint)
{
    if(!player || !checkpoint) return;
    MYRECT prc = player->GetHitRectFromChara();
    MYRECT crc = checkpoint->GetHitRectFromChara();
    if(IsHitBox(prc.x, prc.y, prc.w, prc.h,
        crc.x, crc.y, crc.w, crc.h) != 0)
    {
        if(!checkpoint->IsActivated())
        {
            _checkpointse->Stop();
            checkpoint->Activate();
            _checkpointse->Play();

            // シーンのリスポーン位置を更新（RespawnPlayer が参照する値）
            _playerStartPos = VGet(player->GetX(), player->GetY(), 0.0f);
            _playerStartArrow = player->GetArrow();
            _playerStartHP = player->GetHP();
        }
    }
}


void SceneGameMain::HitCheckEnemy1Player(Enemy* enemy, Player* player) const
{
    if(enemy == nullptr || player == nullptr) return;
    if(!enemy->GetUse() || !player) return;

    // 敵の「攻撃」判定 が プレイヤーの「被弾」判定に当たるケース
    for(int ii = 0; ii < CHARA_HITRECT_NUM; ++ii)
    {
        // 現在のフレームインデックスを取得（tblMotion / SearchFrame を利用）
        int frameIdEnemy = enemy->SearchFrame(tblMotion[enemy->GetMotId()].item[enemy->GetMotCnt()].frameId);
        if(tblFrame[frameIdEnemy].hit[ii].type != ENEMY_HITRECT_TYPE_ATTACK) continue;

        for(int jj = 0; jj < CHARA_HITRECT_NUM; ++jj)
        {
            int frameIdPlayer = player->SearchFrame(tblMotion[player->GetMotId()].item[player->GetMotCnt()].frameId);
            if(tblFrame[frameIdPlayer].hit[jj].type != PLAYER_HITRECT_TYPE_DAMAGE) continue;

            MYRECT rc_e = enemy->GetHitRectFromFrame(
                frameIdEnemy,
                ii,
                static_cast<int>(enemy->GetX()),
                static_cast<int>(enemy->GetY()),
                tblMotion[enemy->GetMotId()].mirror_lr
            );
            MYRECT rc_p = player->GetHitRectFromFrame(
                frameIdPlayer,
                static_cast<int>(jj),
                static_cast<int>(player->GetX()),
                static_cast<int>(player->GetY()),
                tblMotion[player->GetMotId()].mirror_lr
            );

            if(IsHitBox(rc_p.x, rc_p.y, rc_p.w, rc_p.h, rc_e.x, rc_e.y, rc_e.w, rc_e.h) != 0)
            {
                // プレイヤーが被弾
                // 被弾方向に向ける（相手のX位置を基準）
                if(player->GetX() > enemy->GetX())
                {
                    player->SetArrow(-1);
                }
                else
                {
                    player->SetArrow(1);
                }

                // プレイヤー側のダメージ処理（既存の API を使う）
                player->SetDamage();
                player->SetHitNoCnt(60); // 無敵時間など（必要なら調整）
                return; // 一回ヒットしたら十分なので抜ける（挙動を変えたければ削除）
            }
        }
    }
}

// プレイヤーとゴールの当たり判定
void SceneGameMain::HitCheckPlayerGoal(Player* player, Goal* goal)
{
    if(!_goalActive) return; // ボス撃破待ちなら無視

    if(IsHitBox(
        static_cast<int>(player->GetX()),
        static_cast<int>(player->GetY()),
        static_cast<int>(player->GetHW()),
        static_cast<int>(player->GetHH()),
        static_cast<int>(goal->GetX()),
        static_cast<int>(goal->GetY()),
        static_cast<int>(goal->GetHW()),
        static_cast<int>(goal->GetHH())
    ) != 0)
    {
        if(_goalFadeRequested) return; // 既にフェード中なら無視

        // ゴールに触れた -> フェードアウト開始して遷移要求
        _goalFadeRequested = true;
        _goalFadeTargetStage = _stageno;
        _gamePause = 1; // ゲーム処理停止

        if(_bgm) { _bgm->Stop(); }

        // ステージ3（最終ステージ）のみ60フレーム、それ以外は30フレームでフェードアウト
        int fadeDuration;
        if(_stageno == 3)
        {
            fadeDuration = 60;
        }
        else
        {
            fadeDuration = 30;
        }
        ColorFadeOut(0, 0, 0, fadeDuration);
    }
}

void SceneGameMain::HitCheckPlayerEnemy2Bullet(Player* player, std::vector<Bullet*>& bullet) const
{
    for(auto* b : bullet)
    {
        if(player == nullptr || b == nullptr) { return; }
        if(!b->GetUse()) { continue; }
        if(IsHitBox(
            static_cast<int>(player->GetX()),
            static_cast<int>(player->GetY()),
            static_cast<int>(player->GetHW()),
            static_cast<int>(player->GetHH()),
            static_cast<int>(b->GetX()),
            static_cast<int>(b->GetY()),
            static_cast<int>(b->GetHW()),
            static_cast<int>(b->GetHH())
        ) != 0)
        {
            // 当たり判定がヒットした場合の処理
            player->SetDamage();
            player->SetHitNoCnt(60); // 無敵時間120フレーム
            b->SetUse(false); // 弾を消す
            break; // 1発ヒットしたらループを抜ける
        }
    }
}

// プレイヤーとボス弾の当たり判定
void SceneGameMain::HitCheckPlayerBossBullet(Player* player, std::vector<BossBullet*>& bullet) const
{
   

    for(auto* b : bullet)
    {
        if(player == nullptr || b == nullptr) { return; }
        if(!b->GetUse()) continue;

        if(IsHitBox(
            static_cast<int>(player->GetX()),
            static_cast<int>(player->GetY()),
            static_cast<int>(player->GetHW()),
            static_cast<int>(player->GetHH()),
            static_cast<int>(b->GetX()),
            static_cast<int>(b->GetY()),
            static_cast<int>(b->GetHW()),
            static_cast<int>(b->GetHH())
        ) != 0)
        {
            player->SetDamage();
            player->SetHitNoCnt(60); // 無敵時間120フレーム
            b->SetUse(false);
            break; // 1発ヒットで終了
        }
    }
}

void SceneGameMain::CheckPlayerWorldBounds(Player* player)
{
    if(!player || !_mapData) return;

    MYRECT rc = player->GetHitRectFromChara();
    int worldW = _mapData->GetWorldSizeW();
    int worldH = _mapData->GetWorldSizeH();

    if(IsHitBox(rc.x, rc.y, rc.w, rc.h, 0, 0, worldW, worldH) == 0)
    {
        int adjustX = 0;
        int adjustY = 0;

        if(rc.x < 0) { adjustX = -static_cast<int>(rc.x); }
        else if(rc.x + rc.w > worldW) { adjustX = static_cast<int>(worldW - (rc.x + rc.w)); }

        if(rc.y < 0) { adjustY = -static_cast<int>(rc.y); }
        else if(rc.y + rc.h > worldH) { adjustY = static_cast<int>(worldH - (rc.y + rc.h)); }

        const int kDeepFallThreshold = 800;
        if(rc.y + rc.h > worldH && static_cast<int>(player->GetY()) - worldH > kDeepFallThreshold)
        {
            // 深い落下はチェックポイントへ（先に立ちモーションにする）
            player->SetToStandMotion();
            player->StopDash();
            player->SetAttack(false);
            player->SetCanDash(false);
            player->SetHitNoCnt(60);

            player->RespawnAtSaved();
            _cam._pos = VGet(static_cast<float>(player->GetX()), static_cast<float>(player->GetY() - _moveY), 0.0f);
            return;
        }

        if(adjustX != 0 || adjustY != 0)
        {
            // ここで先に立ちモーションに戻す（→ プレイヤー状態を立ちに固定）
            player->SetToStandMotion();
            player->StopDash();            // ダッシュを確実に解除
            player->SetAttack(false);
            player->SetCanDash(false);
            player->SetJumpnum(1);
            player->SetHitNoCnt(30);

            // 押し戻し（モーションを立ちにした後で位置を補正）
            player->SetX(static_cast<int>(player->GetX() + adjustX));
            player->SetY(static_cast<int>(player->GetY() + adjustY));

            // 押し戻し直後の誤入力防止（任意）
            _startInputDelay = 6;

            // カメラ合わせ
            _cam._pos = VGet(static_cast<float>(player->GetX()), static_cast<float>(player->GetY() - 250), 0.0f);// - _moveY
        }
        else
        {
            // 万一：補正できない場合は保険で前フレームに戻す（必要なら順序を同様に）
            player->RestorePrevPos();
            player->SetToStandMotion();
            player->StopDash();
            player->SetAttack(false);
            player->SetCanDash(false);
            player->SetHitNoCnt(30);
        }
    }
}

void SceneGameMain::CheckEnemyWorldBounds(EnemyBase* enemy)
{
    if(!enemy || !_mapData) return;

    MYRECT rc = enemy->GetHitRectFromChara();
    int worldW = _mapData->GetWorldSizeW();
    int worldH = _mapData->GetWorldSizeH();

    // ワールド外なら IsHitBox は 0 を返す
    if(IsHitBox(rc.x, rc.y, rc.w, rc.h, 0, 0, worldW, worldH) == 0)
    {
        int adjustX = 0;
        int adjustY = 0;

        if(rc.x < 0) { adjustX = -static_cast<int>(rc.x); }
        else if(rc.x + rc.w > worldW) { adjustX = static_cast<int>(worldW - (rc.x + rc.w)); }

        if(rc.y < 0) { adjustY = -static_cast<int>(rc.y); }
        else if(rc.y + rc.h > worldH) { adjustY = static_cast<int>(worldH - (rc.y + rc.h)); }

        // 位置補正
        if(adjustX != 0 || adjustY != 0)
        {
            enemy->SetX(static_cast<int>(enemy->GetX() + adjustX));
            enemy->SetY(static_cast<int>(enemy->GetY() + adjustY));

            // 水平方向で外に出た場合は向きを反転して種別ごとにモーションを戻す
            if(adjustX != 0)
            {
                enemy->SetArrow(-enemy->GetArrow());

                // 攻撃中などは無理にモーションを切り替えない（isAttacking があれば）
                bool isAttacking = false;
                // try cast to common API ifavailable
                if(auto e = dynamic_cast<Enemy*>(enemy)) { isAttacking = e->IsAttacking(); }
                else if(auto e2 = dynamic_cast<Enemy2*>(enemy)) { isAttacking = e2->IsAttacking(); }
                else if(auto b1 = dynamic_cast<Boss1*>(enemy)) { isAttacking = b1->IsAttacking(); }
                else if(auto b2 = dynamic_cast<Boss2*>(enemy)) { isAttacking = b2->IsAttacking(); }
                else if(auto b3 = dynamic_cast<Boss3*>(enemy)) { isAttacking = b3->IsAttacking(); }

                if(!isAttacking)
                {
                    // Enemy（歩行型）
                    if(auto e = dynamic_cast<Enemy*>(enemy))
                    {
                        if(e->GetArrow() < 0) e->ChangeMotion(PT_ENEMY1_L_RUN);
                        else e->ChangeMotion(PT_ENEMY1_R_RUN);
                        e->SetMoving(true);
                    }
                    // Boss1
                    else if(auto b1 = dynamic_cast<Boss1*>(enemy))
                    {
                        if(b1->GetArrow() < 0) b1->ChangeMotion(PT_BOSS_L_MOVE_SIDE);
                        else b1->ChangeMotion(PT_BOSS_R_MOVE_SIDE);
                        b1->SetMoving(true);
                    }
                    // Boss2 / Boss3 （コードベースに合わせて既存の戻し方を使用）
                    else if(auto b2 = dynamic_cast<Boss2*>(enemy))
                    {
                        if(b2->GetArrow() < 0) { b2->ChangeMotion(PT_BOSS_R_MOVE_UP); }
                        else { b2->ChangeMotion(PT_BOSS_R_MOVE_DOWN); }
                        b2->SetMoving(true);
                    }
                    else
                    {
                        // その他は移動フラグだけ戻す
                        enemy->SetMoving(true);
                    }
                }
                else
                {
                    // 攻撃中でも移動フラグは真にしておく
                    enemy->SetMoving(true);
                }
            }
            else
            {
                // 垂直方向のみの補正なら向きは変えず移動フラグだけ戻す
                enemy->SetMoving(true);
            }
        }
        else
        {
            // 補正できない場合は矢印だけ反転しておく
            enemy->SetArrow(-enemy->GetArrow());
            enemy->SetMoving(true);
        }
    }
}