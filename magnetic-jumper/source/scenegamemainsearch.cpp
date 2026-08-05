#include "scenegamemain.h"
#include "Player.h"
#include "Enemy.h"
#include "Boss1.h"
#include "Boss2.h"
#include "Boss3.h"
#include "enemy2.h"

// プレイヤーと敵1の索敵範囲
void SceneGameMain::HitCheckPlayerSearchCircleEnemy(Player* player, Enemy* enemy) const
{
    if(player == nullptr) { return; }
    if(!enemy || !enemy->GetUse()) { return; }
    int px = static_cast<int>(player->GetX());
    int py = static_cast<int>(player->GetY());
    int pw = static_cast<int>(player->GetHW());
    int ph = static_cast<int>(player->GetHH());


    int ex = static_cast<int>(enemy->GetX());
    int ey = static_cast<int>(enemy->GetY());
    // 敵ごとの探索半径を使う（未設定ならデフォルト300）
    int r = static_cast<int>(enemy->GetSearchRadius());
    if(r <= 0) { r = 300; }

    // プレイヤーが範囲内
    if(IsHitBoxCircle(ex, ey, r, px, py, pw, ph) != 0)
    {
        // 範囲内になったら攻撃を開始（既に攻撃中なら再発火しない）
        int mid = enemy->GetMotId();
        if(!enemy->IsAttacking() && mid != PT_ENEMY1_L_ATTACK && mid != PT_ENEMY1_R_ATTACK)
        {
            if(px > ex)
            {
                enemy->ChangeMotion(PT_ENEMY1_L_ATTACK);
                enemy->SetArrow(-1);
            }
            else
            {
                enemy->ChangeMotion(PT_ENEMY1_R_ATTACK);
                enemy->SetArrow(1);
            }
            // 即座に状態フラグを切り替えておく（Enemy::Process でも補正する）
            enemy->SetMoving(false);
            enemy->SetAttacking(true);
        }
    }
    else
    {
        // 範囲外：敵が既に攻撃中なら割り込まず、攻撃が終わるのを待つ
        if(!enemy->IsAttacking())
        {
            // 攻撃中でなければ通常の走るモーションに戻す
            if(enemy->GetArrow() < 0)
            {
                enemy->ChangeMotion(PT_ENEMY1_L_RUN);
            }
            else
            {
                enemy->ChangeMotion(PT_ENEMY1_R_RUN);
            }
            // 復帰時は移動フラグをオン
            enemy->SetMoving(true);
        }
    }
}

// プレイヤーと敵2の索敵範囲
void SceneGameMain::HitCheckPlayerSearchCircleEnemy2(Player* player, Enemy2* enemy2) const
{
    if(player == nullptr) { return; }
    if(!enemy2 || !enemy2->GetUse()) { return; }
    int px = static_cast<int>(player->GetX());
    int py = static_cast<int>(player->GetY());
    int pw = static_cast<int>(player->GetHW());
    int ph = static_cast<int>(player->GetHH());
    int ex = static_cast<int>(enemy2->GetX());
    int ey = static_cast<int>(enemy2->GetY());
    int r = static_cast<int>(enemy2->GetSearchRadius());
    if(r <= 0) { r = 300; }

    // プレイヤーが範囲内
    if(IsHitBoxCircle(ex, ey, r, px, py, pw, ph) != 0)
    {
        // 範囲内になったら攻撃を開始（既に攻撃中なら再発火しない）
        int mid = enemy2->GetMotId();
        if(!enemy2->IsAttacking() && mid != PT_ENEMY2_L_ATTACK && mid != PT_ENEMY2_R_ATTACK)
        {
            // プレイヤーの位置に応じて向きを正しく設定
            float dx = static_cast<float>(px - ex);
            float dy = static_cast<float>(py - ey);

            if(px > ex)
            {
                // プレイヤーが右側：右向き攻撃
                enemy2->ChangeMotion(PT_ENEMY2_R_ATTACK);
                enemy2->SetArrow(1);
            }
            else
            {
                // プレイヤーが左側：左向き攻撃
                enemy2->ChangeMotion(PT_ENEMY2_L_ATTACK);
                enemy2->SetArrow(-1);
            }

            // 弾を発射する方向を保存しておく（正規化）
            float distance = std::sqrt(dx * dx + dy * dy);
            if(distance > 0.01f)
            {
                enemy2->SetDirX(dx / distance);
                enemy2->SetDirY(dy / distance);
            }

            // クールタイムをリセット
            enemy2->SetWaitTimer(enemy2->GetWaitTimerMax()); // 60フレーム（1秒）に設定
            enemy2->SetAttacking(true);
        }
    }
    else
    {
        // 範囲外：敵が既に攻撃中なら割り込まず、攻撃が終わるのを待つ
        if(!enemy2->IsAttacking())
        {
            // 攻撃中でなければ通常の待機モーションに戻す
            if(enemy2->GetArrow() < 0)
            {
                enemy2->ChangeMotion(PT_ENEMY2_L_IDLE);
            }
            else
            {
                enemy2->ChangeMotion(PT_ENEMY2_R_IDLE);
            }
        }
    }
}


// プレイヤーとボス1との索敵範囲
void SceneGameMain::HitCheckPlayerSearchCircleBoss1(Player* player, Boss1* boss1) const
{
    int px = static_cast<int>(player->GetX());
    int py = static_cast<int>(player->GetY());
    int pw = static_cast<int>(player->GetHW());
    int ph = static_cast<int>(player->GetHH());

    int ex = static_cast<int>(boss1->GetX());
    int ey = static_cast<int>(boss1->GetY());
    int r = static_cast<int>(boss1->GetSearchRadius());
    if(r <= 0) { r = 300; }


    // プレイヤーが範囲内
    if(IsHitBoxCircle(ex, ey, r, px, py, pw, ph) != 0)
    {


        // 範囲内になったら攻撃を開始（既に攻撃中なら再発火しない）
        int mid = boss1->GetMotId();

        if(mid == PT_BOSS_L_DAMAGE || mid == PT_BOSS_R_DAMAGE)
        {
            return;
        }

        if(!boss1->IsAttacking() && mid != PT_BOSS_L_SLASH && mid != PT_BOSS_R_SLASH)
        {
            if(px > ex)
            {
                boss1->ChangeMotion(PT_BOSS_R_SLASH);
                boss1->SetArrow(-1);
            }
            else
            {
                boss1->ChangeMotion(PT_BOSS_L_SLASH);
                boss1->SetArrow(1);
            }
            boss1->SetMoving(false);
            boss1->SetAttacking(true);
        }

        else
        {

            if(mid == PT_BOSS_L_SLASH || mid == PT_BOSS_R_SLASH)
            {
                // 攻撃中はフラグ維持
                return;
            }

            boss1->SetAttacking(false);
            boss1->SetMoving(true);
            if(boss1->GetArrow() < 0)
                boss1->ChangeMotion(PT_BOSS_L_MOVE_SIDE);
            else
                boss1->ChangeMotion(PT_BOSS_R_MOVE_SIDE);

        }
    }

}

// プレイヤーとボス2との索敵範囲
void SceneGameMain::HitCheckPlayerSearchCircleBoss2(Player* player, Boss2* boss2) const
{

    int px = static_cast<int>(player->GetX());
    int py = static_cast<int>(player->GetY());
    int pw = static_cast<int>(player->GetHW());
    int ph = static_cast<int>(player->GetHH());
    int ex = static_cast<int>(boss2->GetX());
    int ey = static_cast<int>(boss2->GetY());
    int r = static_cast<int>(boss2->GetSearchRadius());
    if(r <= 0) { r = 300; }
    // プレイヤーが範囲内
    if(IsHitBoxCircle(ex, ey, r, px, py, pw, ph) != 0)
    {
        // 範囲内になったら攻撃を開始（既に攻撃中なら再発火しない）
        int mid = boss2->GetMotId();



        if(!boss2->IsAttacking() && mid != PT_BOSS_L_SHOT && mid != PT_BOSS_R_SHOT)
        {
            // プレイヤーの位置に応じて向きを変える
            float dx = static_cast<float>(px - ex);
            float dy = static_cast<float>(py - ey);

            if(px < ey)
            {
                boss2->ChangeMotion(PT_BOSS_L_SHOT);
                boss2->SetArrow(1);
            }
            else
            {
                boss2->ChangeMotion(PT_BOSS_R_SHOT);
                boss2->SetArrow(-1);
            }

            //弾を発射する方向を保存しておく
            float distance = std::sqrt(dx * dx + (static_cast<float>(py) - static_cast<float>(ey)) * (static_cast<float>(py) - static_cast<float>(ey)));
            if(distance > 0.01f)
            {
                boss2->SetbulletDirX2(dx / distance);
                boss2->SetbulletDirY2((static_cast<float>(py) - static_cast<float>(ey)) / distance);
            }

            //クールタイムをリセット
            boss2->SetWaitTimer(boss2->GetWaitTimerMax()); // 60フレーム（1秒）に設定
            boss2->SetAttacking(true);
        }
    }
    else
    {
        int mid = boss2->GetMotId();
        if(mid == PT_BOSS_L_SHOT || mid == PT_BOSS_R_SHOT)
        {
            // 攻撃中はフラグ維持
            return;
        }

        // 範囲外：敵が既に攻撃中なら割り込まず、攻撃が終わるのを待つ
        if(!boss2->IsAttacking())
        {
            // 攻撃中でなければ通常の走るモーションに戻す
            if(boss2->GetArrow() < 0)
            {
                boss2->ChangeMotion(PT_BOSS_R_MOVE_UP);
            }
            else
            {
                boss2->ChangeMotion(PT_BOSS_R_MOVE_DOWN);
            }
        }
    }
}

// プレイヤーとボス3との索敵範囲
void SceneGameMain::HitCheckPlayerSearchCircleBoss3(Player* player, Boss3* boss3) const
{

    int px = static_cast<int>(player->GetX());
    int py = static_cast<int>(player->GetY());
    int pw = static_cast<int>(player->GetHW());
    int ph = static_cast<int>(player->GetHH());
    int ex = static_cast<int>(boss3->GetX());
    int ey = static_cast<int>(boss3->GetY());
    int r = static_cast<int>(boss3->GetSearchRadius());
    if(r <= 0) { r = 300; }
    // プレイヤーが範囲内
    if(IsHitBoxCircle(ex, ey, r, px, py, pw, ph) != 0)
    {
        // 範囲内になったら攻撃を開始（既に攻撃中なら再発火しない）
        int mid = boss3->GetMotId();

        if(mid == PT_BOSS_L_DAMAGE || mid == PT_BOSS_R_DAMAGE)
        {
            return;
        }

        if(!boss3->IsAttacking() && mid != PT_BOSS_L_SHOT && mid != PT_BOSS_R_SHOT)
        {
            // プレイヤーの位置に応じて向きを変える
            float dx = static_cast<float>(px - ex);

            if(dx > 0)
            {
                boss3->ChangeMotion(PT_BOSS_L_SHOT);
                boss3->SetArrow(1);
            }
            else
            {
                boss3->ChangeMotion(PT_BOSS_R_SHOT);
                boss3->SetArrow(-1);
            }

            //弾を発射する方向を保存しておく
            float distance = std::sqrt(dx * dx + (static_cast<float>(py) - static_cast<float>(ey)) * (static_cast<float>(py) - static_cast<float>(ey)));
            if(distance > 0.01f)
            {
                boss3->SetbulletDirX3(dx / distance);
                boss3->SetbulletDirY3((static_cast<float>(py) - static_cast<float>(ey)) / distance);
            }

            //クールタイムをリセット
            boss3->SetWaitTimer(boss3->GetWaitTimerMax()); // 60フレーム（1秒）に設定
            boss3->SetAttacking(true);
        }
    }
    else
    {
        int mid = boss3->GetMotId();
        if(mid == PT_BOSS_L_SHOT || mid == PT_BOSS_R_SHOT)
        {
            // 攻撃中はフラグ維持
            return;
        }

        // 範囲外：敵が既に攻撃中なら割り込まず、攻撃が終わるのを待つ
        if(!boss3->IsAttacking())
        {
            if(boss3->GetArrow() < 0)
            {
                boss3->ChangeMotion(PT_BOSS_L_IDLE);
            }
            else
            {
                boss3->ChangeMotion(PT_BOSS_R_IDLE);
            }
        }
    }
}

