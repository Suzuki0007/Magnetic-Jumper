#include "scenegamemain.h"


// 歩きエフェクト追加
void SceneGameMain::AddDashEffect(VECTOR pos, int arrow, int motId)
{
    // 未使用エフェクトを探す
    for(auto& dasheffect : _dasheffect)
    {
		// 未使用エフェクトが見つかったら設定して終了
		if(!dasheffect->GetUse())                                   // 未使用エフェクトを探す
        {
			dasheffect->SetEffect(pos, motId, arrow, true);         // エフェクトを設定する
            return;
        }
    }
    // 未使用エフェクトがなければ新規作成
    Dasheffect* newEffect = new Dasheffect(this, arrow);            // エフェクトを作成する
	newEffect->SetEffect(pos, motId, arrow, true);                  // エフェクトを設定する
	_dasheffect.push_back(newEffect);                               // エフェクトを追加する
}

// ジャンプエフェクト追加
void SceneGameMain::AddJumpEffect(VECTOR pos, int arrow, int motId)
{
    // 未使用エフェクトを探す
    for(auto& jumpeffect : _jumpeffect)
    {
		// 未使用エフェクトが見つかったら設定して終了
		if(!jumpeffect->GetUse())                                   // 未使用エフェクトを探す
        {
			jumpeffect->SetEffect(pos, motId, arrow, true);         // エフェクトを設定する
            return;
        }
    }
    // 未使用エフェクトがなければ新規作成
	JumpEffect* newJumpEffect = new JumpEffect();                   // エフェクトを作成する
	newJumpEffect->SetEffect(pos, motId, arrow, true);              // エフェクトを設定する
	_jumpeffect.push_back(newJumpEffect);                           // エフェクトを追加する
}

// ダメージエフェクト追加
void SceneGameMain::AddDamageEffect(VECTOR pos, int motId)
{
    // 未使用エフェクトを探す
    for(auto& damageeffect : _damageeffect)
    {
		// 未使用エフェクトが見つかったら設定して終了
		if(!damageeffect->GetUse())                                 // 未使用エフェクトを探す
        {
			damageeffect->SetNoArrowEffect(pos, motId, true);       // エフェクトを設定する
            return;
        }
    }
    // 未使用エフェクトがなければ新規作成
	DamageEffect* newEffect = new DamageEffect();                   // エフェクトを作成する
	newEffect->SetNoArrowEffect(pos, motId, true);                  // エフェクトを設定する
	_damageeffect.push_back(newEffect);                             // エフェクトを追加する
}

// 着地エフェクト追加
void SceneGameMain::AddLandingEffect(VECTOR pos, int arrow, int motId)
{
    // 未使用エフェクトを探す
    for(auto& landingeffect : _landingeffect)
    {
		// 未使用エフェクトが見つかったら設定して終了
		if(!landingeffect->GetUse())                                // 未使用エフェクトを探す
        {
			landingeffect->SetEffect(pos, motId, arrow, true);      // エフェクトを設定する
            return;
        }
    }
    // 未使用エフェクトがなければ新規作成
	LandingEffect* newLandingEffect = new LandingEffect();          // エフェクトを作成する
	newLandingEffect->SetEffect(pos, motId, arrow, true);           // エフェクトを設定する
	_landingeffect.push_back(newLandingEffect);                     // エフェクトを追加する
}

// ダッシュエフェクト追加
void SceneGameMain::AddDashingEffect(DashingEffect* dashingeffect)
{
	_dashingeffect.push_back(dashingeffect);                        // エフェクトを追加する
}

// エネミーの弾追加
void SceneGameMain::AddEnemyBullet(Bullet* bullet)
{
	_enemyBullet.push_back(bullet);                                 // エネミーの弾を追加
}

// ボスの弾追加
void SceneGameMain::AddBossBullet(BossBullet* bullet)
{
	_bossBullet.push_back(bullet);                                  // ボスの弾を追加
}

// キックエフェクト追加
void SceneGameMain::AddKickEffect(KickEffect* kickEffect)
{
	_kickeffect.push_back(kickEffect);                              // キックエフェクトを追加
}

// エネミースラッシュエフェクト追加
void SceneGameMain::AddEnemySlashEffect(VECTOR pos, int arrow, int motId)
{
    // 未使用エフェクトを探す
    for(auto& enemyslasheffect : _enemySlasheffect)
    {
		// 未使用エフェクトが見つかったら設定して終了
		if(!enemyslasheffect->GetUse())                             // 未使用エフェクトを探す
        {
			enemyslasheffect->SetEffect(pos, motId, arrow, true);   // エフェクトを設定する
            return;
        }
    }
    // 未使用エフェクトがなければ新規作成
	EnemySlashEffect* newEffect = new EnemySlashEffect();           // エフェクトを作成
	newEffect->SetEffect(pos, motId, arrow, true);                  // エフェクトを設定する
	_enemySlasheffect.push_back(newEffect);                         // エフェクトを追加する
}

// エネミーデスエフェクト追加
void SceneGameMain::AddEnemyDeathEffect(VECTOR pos, int arrow, int motId)
{
    // 未使用エフェクトを探す
    for(auto& enemydeatheffect : _enemyDeatheffect)
    {
		// 未使用エフェクトが見つかったら設定して終了
		if(!enemydeatheffect->GetUse())                             // 未使用エフェクトを探す
        {
			enemydeatheffect->SetEffect(pos, motId, arrow, true);   // エフェクトを設定する
            return;
        }
    }
    // 未使用エフェクトがなければ新規作成
	EnemyDeathEffect* newEffect = new EnemyDeathEffect();           // エフェクトを作成
	newEffect->SetEffect(pos, motId, arrow, true);                  // エフェクトを設定する
	_enemyDeatheffect.push_back(newEffect);                         // エフェクトを追加する
}

// ボスストライクエフェクト追加
void SceneGameMain::AddBossStrikeEffect(VECTOR pos, int arrow, int motId)
{
    // 未使用エフェクトを探す
    for(auto& bossstrike : _bossstrike)
    {
		// 未使用エフェクトが見つかったら設定して終了
		if(!bossstrike->GetUse())                                   // 未使用エフェクトを探す
        {
			bossstrike->SetEffect(pos, motId, arrow, true);         // エフェクトを設定する
            return;
        }
    }
    // 未使用エフェクトがなければ新規作成
	BossStrike* newEffect = new BossStrike();                       // エフェクトを作成
	newEffect->SetEffect(pos, motId, arrow, true);                  // エフェクトを設定する
	_bossstrike.push_back(newEffect);                               // エフェクトを追加する
}

// ライフエフェクト追加
void SceneGameMain::AddLifeEffect(VECTOR pos, int motId)
{
    // 未使用エフェクトを探す
    for(auto& LifeEffect : _lifeeffect)
    {
		// 未使用エフェクトが見つかったら設定して終了
		if(!LifeEffect->GetUse())                                   // 未使用エフェクトを探す
        {
			LifeEffect->SetNoArrowEffect(pos, motId, true);         // エフェクトを設定する
            return;
        }
    }
    // 未使用エフェクトがなければ新規作成
	LifeEffect* newEffect = new LifeEffect();                       // エフェクトを作成
	newEffect->SetNoArrowEffect(pos, motId, true);                  // エフェクトを設定する
	_lifeeffect.push_back(newEffect);                               // エフェクトを追加する
}

// スコアアイテムエフェクト追加
void SceneGameMain::AddSitemEffect(VECTOR pos, int motId)
{
    // 未使用エフェクトを探す
    for(auto& SitemEffect : _sitemeffect)
    {
		// 未使用エフェクトが見つかったら設定して終了
		if(!SitemEffect->GetUse())                                  // 未使用エフェクトを探す
        {
			SitemEffect->SetNoArrowEffect(pos, motId, true);        // エフェクトを設定する
            return;
        }
    }
    // 未使用エフェクトがなければ新規作成
	SitemEffect* newEffect = new SitemEffect();                     // エフェクトを作成
	newEffect->SetNoArrowEffect(pos, motId, true);                  // エフェクトを設定する
	_sitemeffect.push_back(newEffect);                              // エフェクトを追加する
}

// エフェクトの削除
void SceneGameMain::CleanUpEffect()
{
    // 使用していないエフェクトを削除

	auto it = _dasheffect.begin();                                  // 歩きエフェクトの先頭
	// 最後までループさせて削除
	while(it != _dasheffect.end())                                  // 歩きエフェクトの最後までループ
    {
		// 使用中かどうか確認
		if(!(*it)->GetUse())                                        // 使用していないなら
        {
			delete* it;                                             // エフェクトを削除
			it = _dasheffect.erase(it);                             // エフェクトリストから削除
        }
		else                                                        // 使用中なら
        {
			it++;                                                   // 次のエフェクトへ
        }
    }

	// ジャンプエフェクトの削除
	auto jt = _jumpeffect.begin();                                  // ジャンプエフェクトの先頭
	// 最後までループさせて削除
	while(jt != _jumpeffect.end())                                  // ジャンプエフェクトの最後までループ
    {
		// 使用中かどうか確認
		if(!(*jt)->GetUse())                                        // 使用していないなら
        {
			delete* jt;                                             // エフェクトを削除
			jt = _jumpeffect.erase(jt);                             // エフェクトリストから削除
        }
		else                                                        // 使用中なら
        {
			jt++;                                                   // 次のエフェクトへ    
        }
    }

	// ダメージエフェクトの削除
	auto kt = _damageeffect.begin();                                // ダメージエフェクトの先頭
	// 最後までループさせて削除
	while(kt != _damageeffect.end())                                // ダメージエフェクトの最後までループ
    {
		// 使用中かどうか確認
		if(!(*kt)->GetUse())                                        // 使用していないなら
        {
			delete* kt;                                             // エフェクトを削除
			kt = _damageeffect.erase(kt);                           // エフェクトリストから削除
        }
        else                                                        // 使用中なら
        {
			kt++;                                                   // 次のエフェクトへ
        }
    }

	// 着地エフェクトの削除
	auto lt = _landingeffect.begin();                               // 着地エフェクトの先頭
	// 最後までループさせて削除
	while(lt != _landingeffect.end())                               // 着地エフェクトの最後までループ
    {
		// 使用中かどうか確認
		if(!(*lt)->GetUse())                                        // 使用していないなら
        {
			delete* lt;                                             // エフェクトを削除
			lt = _landingeffect.erase(lt);                          // エフェクトリストから削除
        }
		else                                                        // 使用中なら
        {
			lt++;                                                   // 次のエフェクトへ
        }
    }

	// ダッシュエフェクトの削除
	auto mt = _dashingeffect.begin();                               // ダッシュエフェクトの先頭
	// 最後までループさせて削除
    while(mt != _dashingeffect.end())
    {
		// 使用中かどうか確認
		if(!(*mt)->GetUse())                                        // 使用していないなら
        {
			delete* mt;                                             // エフェクトを削除
			mt = _dashingeffect.erase(mt);                          // エフェクトリストから削除
        }
		else                                                        // 使用中なら
        {
			++mt;                                                   // 次のエフェクトへ
        }
    }

	// ライフエフェクトの削除
	auto nt = _enemySlasheffect.begin();                            // エネミースラッシュエフェクトの先頭
	// 最後までループさせて削除
	while(nt != _enemySlasheffect.end())                            // エネミースラッシュエフェクトの最後までループ
    {
		// 使用中かどうか確認
		if(!(*nt)->GetUse())                                        // 使用していないなら
        {
			delete* nt;                                             // エフェクトを削除
			nt = _enemySlasheffect.erase(nt);                       // エフェクトリストから削除
        }
		else                                                        // 使用中なら
        {
			++nt;                                                   // 次のエフェクトへ
        }
    }

	// エネミーデスエフェクトの削除
	auto ot = _enemyDeatheffect.begin();                            // エネミーデスエフェクトの先頭
	// 最後までループさせて削除
	while(ot != _enemyDeatheffect.end())                            // エネミーデスエフェクトの最後までループ
    {
		// 使用中かどうか確認
		if(!(*ot)->GetUse())                                        // 使用していないなら
        {
			delete* ot;                                             // エフェクトを削除
			ot = _enemyDeatheffect.erase(ot);                       // エフェクトリストから削除
        }
		else                                                        // 使用中なら
        {
			++ot;                                                   // 次のエフェクトへ
        }
    }

	// キックエフェクトの削除
	auto pt = _kickeffect.begin();                                  // キックエフェクトの先頭
	// 最後までループさせて削除
	while(pt != _kickeffect.end())                                  // キックエフェクトの最後までループ    
    {
		// 使用中かどうか確認
		if(!(*pt)->GetUse())                                        // 使用していないなら 
        {
			delete* pt;                                             // エフェクトを削除
			pt = _kickeffect.erase(pt);                             // エフェクトリストから削除
        }
		else                                                        // 使用中なら
        {
            ++pt;
        }
    }

	// エネミーの弾の削除
	auto et = _enemyBullet.begin();                                 // エネミーの弾の先頭
	// 最後までループさせて削除
	while(et != _enemyBullet.end())                                 // エネミーの弾の最後までループ
    {
		// 使用中かどうか確認
		if(!(*et)->GetUse())                                        // 使用していないなら
        {
			delete* et;                                             // 弾を削除
			et = _enemyBullet.erase(et);                            // 弾リストから削除
        }
		else                                                        // 使用中なら
        {
			++et;                                                   // 次の弾へ
        }
    }

	// ボスの弾の削除
	auto bt = _bossBullet.begin();                                  // ボスの弾の先頭
	// 最後までループさせて削除
	while(bt != _bossBullet.end())                                  // ボスの弾の最後までループ
    {
		// 使用中かどうか確認
		if(!(*bt)->GetUse())                                        // 使用していないなら
        {
			delete* bt;                                             // 弾を削除
			bt = _bossBullet.erase(bt);                             // 弾リストから削除
        }
		else														// 使用中なら
        {
			++bt;													// 次の弾へ
        }
    }

	// ボスストライクエフェクトの削除
	auto qt = _bossstrike.begin();									// ボスストライクエフェクトの先頭
	// 最後までループさせて削除
	while(qt != _bossstrike.end())									// ボスストライクエフェクトの最後までループ
    {
		// 使用中かどうか確認
		if(!(*qt)->GetUse())										// 使用していないなら
        {
			delete* qt;												// エフェクトを削除
			qt = _bossstrike.erase(qt);								// エフェクトリストから削除
        }
		else 														// 使用中なら
        {
			++qt;													// 次のエフェクトへ
        }
    }

	// ライフエフェクトの削除
	auto rt = _lifeeffect.begin();									// ライフエフェクトの先頭
	// 最後までループさせて削除
	while(rt != _lifeeffect.end())									// ライフエフェクトの最後までループ
	{
		// 使用中かどうか確認
		if(!(*rt)->GetUse())										// 使用していないなら
		{
			delete* rt;												// エフェクトを削除
			rt = _lifeeffect.erase(rt);								// エフェクトリストから削除
		}
		else 														// 使用中なら
		{
			++rt;													// 次のエフェクトへ
		}
	}

	// スコアアイテムエフェクトの削除
	auto st = _sitemeffect.begin();									// スコアアイテムエフェクトの先頭
	// 最後までループさせて削除
	while(st != _sitemeffect.end())									// スコアアイテムエフェクトの最後までループ
	{
		// 使用中かどうか確認
		if(!(*st)->GetUse())										// 使用していないなら
		{
			delete* st;												// エフェクトを削除
			st = _sitemeffect.erase(st);							// エフェクトリストから削除
		}
		else 														// 使用中なら
		{
			++st;													// 次のエフェクトへ
		}
	}
}