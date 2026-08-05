#include "scenegamemain.h"
#include "player.h"
#include "enemy.h"
#include "enemy2.h"
#include "enemy1nomove.h"
#include "boss1.h"
#include "boss2.h"
#include "boss3.h"
#include "dfloor.h"
#include "item.h"
#include "life.h"
#include "goal.h"

// キャラ共通処理
void SceneGameMain::ProcessChara()
{
	// ヒットストップ処理
	if(_hitStopCnt % 2 == 0)                                        // 偶数フレームのみ処理
    {	
		// プレイヤーの更新
		if(_player != nullptr && _player->GetHP() > 0)              // プレイヤーが存在し、体力がある場合のみ処理
        {
			_player->SavePrevPos();                                 // 移動前の位置を保存
			_player->Process();                                     // プレイヤーの計算処理
            CheckPlayerWorldBounds(_player);                        // 移動確定後にワールド外チェックして復帰/リスポーン
        }
        _mapData->Process();                                        // マップデータの更新
    }
	// ヒットストップカウント
	if(_hitStopCnt > 0)                                             // ヒットストップ中
    {
		_hitStopCnt--;                                              // カウントダウン
    }

	// ゴールの更新
	if(_goal != nullptr)                                            // ゴールが存在する場合
    {
		_goal->Process();                                           // ゴールの計算処理
    }

	// 歩きエフェクトの更新
    for(auto& effect : _dasheffect)
    {
		if(effect->GetUse())                                        // 使用中かどうか
        {
			effect->Process();                                      // 歩きエフェクトの計算処理
        }
    }

	// ジャンプエフェクトの更新
    for(auto& jumpeffect : _jumpeffect)
    {
		if(jumpeffect->GetUse())                                    // 使用中かどうか
        {
			jumpeffect->Process();                                  // ジャンプエフェクトの計算処理
        }
    }

	// ダメージエフェクトの更新
    for(auto& damageeffect : _damageeffect)
    {
		if(damageeffect->GetUse())                                  // 使用中かどうか
        {
			damageeffect->Process();                                // ダメージエフェクトの計算処理
        }
    }

	// 着地エフェクトの更新
    for(auto& landingeffect : _landingeffect)
    {
		if(landingeffect->GetUse())                                 // 使用中かどうか
        {
			landingeffect->Process();                               // 着地エフェクトの計算処理
        }
    }

	// ダッシュエフェクトの更新
    for(auto& dashingeffect : _dashingeffect)
    {
		if(dashingeffect->GetUse())                                 // 使用中かどうか
        {
			dashingeffect->Process();                               // ダッシュエフェクトの計算処理
        }
    }

	// エネミースラッシュエフェクトの更新
    for(auto& enemySlasheffect : _enemySlasheffect)
    {
		if(enemySlasheffect->GetUse())                              // 使用中かどうか
        {
			enemySlasheffect->Process();                            // エネミースラッシュエフェクトの計算処理
        }
    }

	// エネミーデスエフェクトの更新
    for(auto& enemydeatheffect : _enemyDeatheffect)
    {
		if(enemydeatheffect->GetUse())                              // 使用中かどうか
        {
			enemydeatheffect->Process();                            // エネミーデスエフェクトの計算処理
        }
    }

	// ボスストライクエフェクトの更新
    for(auto& bossstrike : _bossstrike)
    {
		if(bossstrike->GetUse())                                    // 使用中かどうか
        {
			bossstrike->Process();                                  // ボスストライクエフェクトの計算処理
        }
    }

	// キックエフェクトの更新
    for(auto& kickeffect : _kickeffect)
    {
		if(kickeffect->GetUse())                                    // 使用中かどうか
        {
			kickeffect->Process();                                  // キックエフェクトの計算処理
        }
    }

	// ライフエフェクトの更新
    for(auto& LifeEffect : _lifeeffect)
    {
		if(LifeEffect->GetUse())                                    // 使用中かどうか
        {
			LifeEffect->Process();                                  // ライフエフェクトの計算処理
        }
    }

	// スコアアイテムエフェクトの更新
    for(auto& itemeffect : _sitemeffect)
    {
		if(itemeffect->GetUse())                                    // 使用中かどうか
        {
			itemeffect->Process();                                  // スコアアイテムエフェクトの計算処理
        }
    }

	// 敵の更新
    for(auto& enemy : _enemy)
    {
		// 敵が存在しない場合はスキップ
        if(!enemy)
        {
			continue;                                               // 次の敵へ
        }
		// 敵が使用中の場合のみ処理
		if(enemy->GetUse())                                         // 敵が使用中だったら
        {
			HitCheckPlayerSearchCircleEnemy(_player, enemy);        // プレイヤーと敵の探索円の当たり判定
        }
		enemy->Process();                                           // 敵の計算処理

        CheckEnemyWorldBounds(enemy);                               // ワールド外チェック
    }

	// 敵2の更新
    for(auto& Enemy2 : _enemy2)
    {
		// 敵が存在しない場合はスキップ
        if(!Enemy2)
        {
			continue;                                               // 次の敵へ
        }
		// 敵が使用中の場合のみ処理
		if(Enemy2->GetUse())                                        // 敵が使用中だったら
        {
			HitCheckPlayerSearchCircleEnemy2(_player, Enemy2);      // プレイヤーと敵の探索円の当たり判定
        }
		Enemy2->Process();                                          // 敵2の計算処理
    }

	// 動かない敵1の更新
    for(auto& Enemy1nm : _enemy1NoMove)
    {
		Enemy1nm->Process();                                        // 動かない敵1の計算処理
    }

    for(auto& Boss1 : _boss1)
    {
        if(Boss1)
        {
			Boss1->Process();                                       // ボス1の計算処理
        }
        CheckEnemyWorldBounds(Boss1);                               // ワールド外チェック
    }

	// ボス2の更新
    for(auto& Boss2 : _boss2)
    {
        if(Boss2)
        {
			Boss2->Process();                                       // ボス2の計算処理

        }
        CheckEnemyWorldBounds(Boss2);                               // ワールド外チェック
    }

	// ボス3の更新
    for(auto& Boss3 : _boss3)
    {
        if(Boss3)
        {
			Boss3->Process();                                       // ボス3の計算処理
        }
    }

	// ボス1の索敵範囲
    for(auto& Boss1 : _boss1)
    {
		if(Boss1 && Boss1->GetUse())                                // 使用中かどうか
        {
			HitCheckPlayerSearchCircleBoss1(_player, Boss1);        // 索敵範囲との当たり判定
        }
    }

	// ボス2の索敵範囲
    for(auto& Boss2 : _boss2)
    {
		if(Boss2 && Boss2->GetUse())                                // 使用中かどうか
        {
			HitCheckPlayerSearchCircleBoss2(_player, Boss2);        // 索敵範囲との当たり判定
        }
    }

	// ボス3との当たり判定
    for(auto& Boss3 : _boss3)
    {
		if(Boss3 && Boss3->GetUse())                                // 使用中かどうか
        {
			HitCheckPlayerSearchCircleBoss3(_player, Boss3);        // 索敵範囲との当たり判定
        }
    }

	// アイテムの更新
    for(auto& item : _item)
    {
		item->Process();                                            // アイテムの計算処理
    }

	// スコアアイテムの更新
    for(auto& Sitem : _Sitem)
    {
		Sitem->Process();                                           // スコアアイテムの計算処理
    }

	// ダメージ床の更新
    for(auto& dfloor : _dfloor)
    {
		dfloor->Process();                                          // ダメージ床の計算処理
    }

	// 発射台の更新
    for(auto& launchPad : _launchPad)
    {
        if(launchPad)
        {
			launchPad->Process();                                   // 発射台の計算処理 
        }
    }

	// プレイヤー関連の当たり判定処理

	// 発射台との当たり判定
    for(auto& LaunchPad : _launchPad)
    {
		HitCheckPlayerLaunchPad(_player, LaunchPad);                // 発射台との当たり判定
    }

	// 敵との当たり判定
    for(auto& enemy1 : _enemy)
    {
		if(enemy1 && enemy1->GetUse())                              // 敵が使用中だったら
        {
			HitCheckPlayerEnemyBase(_player, enemy1);               // プレイヤーとエネミーの当たり判定
        }
    }

	// 敵2との当たり判定
    for(auto& enemy2 : _enemy2)
    {
		if(enemy2 && enemy2->GetUse())                              // 敵が使用中だったら
        {
			HitCheckPlayerEnemyBase(_player, enemy2);               // プレイヤーとエネミー2の当たり判定
        }
    }

	// 動かない敵1との当たり判定
    for(auto& enemy1nm : _enemy1NoMove)
    {
		if(enemy1nm && enemy1nm->GetUse())                          // 敵が使用中だったら
        {
			HitCheckPlayerEnemyBase(_player, enemy1nm);             // プレイヤーと動かないエネミー1の当たり判定
        }
    }

	// アイテムとの当たり判定
    for(auto& item : _item)
    {
		if(item->GetHP() >= 0)                                      // アイテムが存在する場合
        {
            HitCheckPlayerItem(_player, item);                      // アイテムとの当たり判定
        }

    }

	// スコアアイテムとの当たり判定
    for(auto& Sitem : _Sitem)
    {
        HitCheckPlayerSitem(_player, Sitem);                        // アイテムとの当たり判定
    }

	// ダメージ床との当たり判定
    for(auto& dfloor : _dfloor)
    {
        HitCheckPlayerDfloor(_player, dfloor);                      // ダメージ床との当たり判定
    }

	// ボス1との当たり判定
    for(auto& Boss1 : _boss1)
    {
		if(Boss1 && Boss1->GetUse())                                // 使用中かどうか
        {
            HitCheckPlayerBossBase(_player, Boss1);                 // ボス1との当たり判定
        }
    }

	// ボス2との当たり判定
    for(auto& Boss2 : _boss2)
    {
		if(Boss2 && Boss2->GetUse())                                // 使用中かどうか
        {
            HitCheckPlayerBossBase(_player, Boss2);                 // ボスとの当たり判定
        }
    }

	// ボス3との当たり判定
    for(auto& Boss3 : _boss3)
    {
		if(Boss3 && Boss3->GetUse())                                // 使用中かどうか
        {
            HitCheckPlayerBossBase(_player, Boss3);                 // ボス3との当たり判定
        }
    }

	// チェックポイントとの当たり判定
    for(auto& checkpoint : _checkPoint)
    {
        HitCheckPlayerCheckpoint(_player, checkpoint);              // チェックポイントとの当たり判定
    }
}

// キャラ描画処理
void SceneGameMain::DrawChara(MATRIX mView)
{
    _mapData->Draw(mView);                                                  // マップデータ描画
	
    // ゴールの描画
    for(auto& checkpoint : _checkPoint)
    {
        if(checkpoint != nullptr)                                           // チェックポイントが存在する場合
        {
            checkpoint->Draw(mView);                                        // チェックポイント描画
        }
    }

	// プレイヤーの描画
    if(_player != nullptr)
    {
		// 無敵時間中の点滅処理
		if(_player->GetHitNoCnt() > 0 && _player->IsDamageInvincible())     // 無敵時間中かつダメージ無敵状態の場合
        {
			if(_player->GetHitNoCnt() % 10 < 7)                             // 点滅周期の調整
            {
				_player->Draw(mView);                                       // 通常描画
            }
        }
        else
        {
			_player->Draw(mView);                                           // 通常描画
        }
    }



	// 歩きエフェクトの描画
    for(auto& effect : _dasheffect)
    {
		if(effect != nullptr && effect->GetUse())                           // 使用中かどうか
        {
			effect->Draw(mView);                                            // 歩きエフェクト描画
        }
    }

	// ジャンプエフェクトの描画
    for(auto& jumpeffect : _jumpeffect)
    {
		if(jumpeffect != nullptr && jumpeffect->GetUse())                   // 使用中かどうか
        {
			jumpeffect->Draw(mView);                                        // ジャンプエフェクト描画
        }
    }

	// ダメージエフェクトの描画
    for(auto& damageeffect : _damageeffect)
    {
		if(damageeffect != nullptr && damageeffect->GetUse())               // 使用中かどうか
        {
			damageeffect->Draw();                                           // ダメージエフェクト描画
        }
    }

	// 着地エフェクトの描画
    for(auto& landingeffect : _landingeffect)
    {
		if(landingeffect != nullptr && landingeffect->GetUse())             // 使用中かどうか
        {
			landingeffect->Draw(mView);                                     // 着地エフェクト描画
        }
    }

	// ダッシュエフェクトの描画
    for(auto& dashingeffect : _dashingeffect)
    {
		if(dashingeffect != nullptr && dashingeffect->GetUse())             // 使用中かどうか
        {
			dashingeffect->Draw(mView);                                     // ダッシュエフェクト描画
        }
    }

	// エネミースラッシュエフェクトの描画
    for(auto& enemyslasheffect : _enemySlasheffect)
    {
		if(enemyslasheffect != nullptr && enemyslasheffect->GetUse())       // 使用中かどうか
        {
			enemyslasheffect->Draw(mView);                                  // エネミースラッシュエフェクト描画    
        }
    }

	// エネミーデスエフェクトの描画
    for(auto& enemydeatheffect : _enemyDeatheffect)
    {
		if(enemydeatheffect != nullptr && enemydeatheffect->GetUse())       // 使用中かどうか
        {
			enemydeatheffect->Draw(mView);                                  // エネミーデスエフェクト描画
        }
    }

	// ボスストライクエフェクトの描画
    for(auto& bossstrike : _bossstrike)
    {
		if(bossstrike != nullptr && bossstrike->GetUse())                   // 使用中かどうか
        {
			bossstrike->Draw(mView);                                        // ボスストライクエフェクト描画
        }
    }

	// キックエフェクトの描画
    for(auto& kickeffect : _kickeffect)
    {
		if(kickeffect != nullptr && kickeffect->GetUse())                   // 使用中かどうか
        {
			kickeffect->Draw(mView);                                        // キックエフェクト描画
        }
    }

	// ライフエフェクトの描画
    for(auto& LifeEffect : _lifeeffect)
    {
		if(LifeEffect != nullptr && LifeEffect->GetUse())                   // 使用中かどうか
        {
			LifeEffect->Draw(mView);                                        // ライフエフェクト描画
        }
    }

	// スコアアイテムエフェクトの描画
    for(auto& itemeffect : _sitemeffect)
    {
		if(itemeffect != nullptr && itemeffect->GetUse())                   // 使用中かどうか
        {
			itemeffect->Draw(mView);                                        // スコアアイテムエフェクト描画
        }
    }

	// 敵の描画
    for(auto& enemy : _enemy)
    {
        if(enemy != nullptr)
        {
			enemy->Draw(mView);                                             // 敵描画
        }
    }

	// 敵2の描画
    for(auto& Enemy2 : _enemy2)
    {
        if(Enemy2 != nullptr)
        {
			Enemy2->Draw(mView);                                            // 敵2描画
        }
    }

	// 敵弾の描画
    for(auto& bullet : _enemyBullet)
    {
		if(bullet != nullptr && bullet->GetUse())                           // 使用中かどうか
        {
			bullet->Draw(mView);                                            // 敵弾描画
        }
    }

	// ボス弾の描画
    for(auto& bullet : _bossBullet)
    {
		if(bullet != nullptr && bullet->GetUse())                           // 使用中かどうか
        {
			bullet->Draw(mView);                                            // ボス弾描画
        }
    }

	// 動かない敵1の描画
    for(auto& enemy1nm : _enemy1NoMove)
    {
        if(enemy1nm != nullptr)
        {
			enemy1nm->Draw(mView);                                          // 動かない敵1描画
        }
    }

	// ボス1の描画
    for(auto& Boss1 : _boss1)
    {
		if(Boss1 != nullptr && Boss1->GetUse())                             // 使用中かどうか
        {
			Boss1->Draw(mView);                                             // ボス1描画
        }
    }

	// ボス2の描画
    for(auto& Boss2 : _boss2)
    {
		if(Boss2 != nullptr && Boss2->GetUse())                             // 使用中かどうか
        {
			Boss2->Draw(mView);                                             // ボス2描画
        }
    }

	// ボス3の描画
    for(auto& Boss3 : _boss3)
    {
		if(Boss3 != nullptr && Boss3->GetUse())                             // 使用中かどうか
        {
			Boss3->Draw(mView);                                             // ボス3描画
        }
    }

	// 発射台の描画
    for(auto& LaunchPad : _launchPad)
    {
        if(LaunchPad != nullptr)
        {
			LaunchPad->Draw(mView);                                         // 発射台描画
        }
    }

	// アイテムの描画
    for(auto& item : _item)
    {
        if(item != nullptr)
        {
			item->Draw(mView);                                              // アイテム描画
        }
    }

	// スコアアイテムの描画
    for(auto& Sitem : _Sitem)
    {
        if(Sitem != nullptr)
        {
			Sitem->Draw(mView);                                             // スコアアイテム描画
        }
    }

    _life->Draw(_player);                                                   // ライフ描画

	// ダメージ床の描画
    for(auto& dfloor : _dfloor)
    {
        if(dfloor != nullptr)
        {
			dfloor->Draw(mView);                                            // ダメージ床描画
        }
    }

}