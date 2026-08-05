#define	_CRT_SECURE_NO_WARNINGS		// sprintf()を使うため
#include "DxLib.h"
#include "winmain.h"
#include "gamemain.h"
#include "SceneResult.h"
#include "SceneGameTitle.h"
#include "mydraw.h"


SceneResult::SceneResult() {
	_resultStep = 0;
	_resultStepCnt = 0;
	_resultFinish = 0;
	_resultSECnt = 0;

	// 効果音の読み込み
	for (int i = 0; i < _SE_ALL_; i++) {
		_se[i] = -1;
	}
	_se[SE_TICK_1] = LoadSoundMem("res/se_tick1.wav");
	_se[SE_TICK_2] = LoadSoundMem("res/se_tick2.wav");
	_se[SE_TOTAL] = LoadSoundMem("res/se_total.wav");

	// フェードイン開始
	ColorFadeIn(60);
}

SceneResult::~SceneResult() {
	for (int i = 0; i < _SE_ALL_; i++) {
		if (_se[i] != -1) {
			DeleteSoundMem(_se[i]);
		}
	}
}

void SceneResult::Input() {
	// 何もしない
}

void SceneResult::Process() {
	int nowResultStep = _resultStep;	// Process()開始時のresultStep

	// 次のシーンへ行くか？
	if (_resultStep == 9999) {
		// フェードアウトは終わったか？
		if (IsColorFade() == 0) {
			// 終わっている。タイトルシーンへ
			SceneBase* scene = new SceneGameTitle();
			ChangeScene(scene);
		}
	}

	// Draw()でresultStepが更新されたか？
	if (_oldResultStep == _resultStep) {
		// 更新されていないので、このステップの処理を行う

		if (gPad._trg & PAD_INPUT_1) {
			// リザルトを最後まで表示しているか？
			if (_resultFinish == 0) {
				// していない。次のステップに
				_resultStep++;
			}
			else {
				// している。フェードアウト開始
				ColorFadeOut(0, 0, 0, 60);
				_resultStep = 9999;		// 次のシーンへの移行フェードを示すためにstepを9999にする
			}
		}
		if (gPad._trg & PAD_INPUT_3) { _resultStep = 999; }	// [c]:リザルトを最後まで一気表示
		// 開発用
		if (gPad._trg & PAD_INPUT_2) { _resultStep = 0; _resultSECnt = 0; }		// [x]:最初に戻す
	}

	// カウンタを進めるか？
	if (_oldResultStep == _resultStep && nowResultStep == _resultStep) {
		_resultStepCnt++;
	}
	else {
		// ステップが変わったのでカウンタリセット
		_resultStepCnt = 0;
	}
	_oldResultStep = _resultStep;
}


// リザルト用SE鳴らし
void SceneResult::PlaySE(int seNo) {
	// 今回のSEは鳴らして良いか？
	if (_resultSECnt == _resultSEPlayCnt) {
		// 鳴らす。
		PlaySoundMem(_se[seNo], DX_PLAYTYPE_BACK, TRUE);
		_resultSECnt++;
	}
	_resultSEPlayCnt++;
}

void SceneResult::Draw() {
	//	DrawFormatString(100, 100, GetColor(255, 255, 255), "SceneResult!!");
	char sz[1024];
	int y, size, pitch;
	int allScore = 0;

	// SEカウンタ（PlaySE()を呼び出した回数）を0にする。
	_resultSEPlayCnt = 0;


	// _resultStep 毎に表示するものを分ける
	int resultStepNow = _resultStep;
	int resultStepTarget = 0;		// 変数化することで「今このstepを処理中か、処理が終わった後か」を判断できるようにする。
	if (resultStepNow >= resultStepTarget) {
		while (true) {	// 途中のbreakで抜けられるように入れる
			int resultStepCnt = _resultStepCnt; if (_resultStep != resultStepTarget) { resultStepCnt = 99999; }		// step処理が終わった場合、cntを最大値に
			resultStepCnt -= 60; if (resultStepCnt < 0) { break; }		// 経過カウント分減らし、マイナス値になったらbreakで抜ける

			SetFontSize(48);
			DrawPosString(SCREEN_W / 2, 20, 0, GetColor(255, 255, 255), "- RESULT -");
			resultStepCnt -= 60; if (resultStepCnt < 0) { break; }		// 経過カウント分減らし、マイナス値になったらbreakで抜ける

			// ここまで来たら次のstepに
			if (_resultStep == resultStepTarget) { _resultStep++; }
			break;	// while(true)を抜ける
		}
	}
	resultStepTarget++;

	if (resultStepNow >= resultStepTarget) {
		int enemyNum = 3;				// 敵の種類数
		int enemyScore[] = { 10, 20, 30 };	// 敵1体の点数
		int enemyDeadCnt[] = { 5,10,4 };	// 敵を倒した数
		int score = 0;

		while (true) {	// 途中のbreakで抜けられるように入れる
			int resultStepCnt = _resultStepCnt; if (_resultStep != resultStepTarget) { resultStepCnt = 99999; }		// step処理が終わった場合、cntを最大値に
			size = 32; pitch = 4;  y = 100;

			SetFontSize(size);
			DrawPosString(100, y, -1, GetColor(255, 255, 255), "Enemies:"); y += size + pitch;
			resultStepCnt -= 60; if (resultStepCnt < 0) { break; }		// 経過カウント分減らし、マイナス値になったらbreakで抜ける

			for (int i = 0; i < enemyNum; i++) {
				// 文字列を少しずつ増えるように作っていく
				while (true) {
					PlaySE(SE_TICK_1);
					sprintf(sz, "敵%d", i + 1);
					resultStepCnt -= 20; if (resultStepCnt < 0) { break; }		// 経過カウント分減らし、マイナス値になったらbreakで抜ける(while()を抜けるだけ)
					PlaySE(SE_TICK_1);
					sprintf(sz, "敵%d x%3d =", i + 1, enemyDeadCnt[i]);
					resultStepCnt -= 20; if (resultStepCnt < 0) { break; }		// 経過カウント分減らし、マイナス値になったらbreakで抜ける(while()を抜けるだけ)
					PlaySE(SE_TICK_1);
					sprintf(sz, "敵%d x%3d =%5d", i + 1, enemyDeadCnt[i], enemyScore[i] * enemyDeadCnt[i]);
					resultStepCnt -= 20; if (resultStepCnt < 0) { break; }		// 経過カウント分減らし、マイナス値になったらbreakで抜ける(while()を抜けるだけ)
					break;	// while(true)を抜ける
				}
				DrawPosString(240, y, -1, GetColor(255, 255, 255), sz); y += size + pitch;
				score += enemyScore[i] * enemyDeadCnt[i];
				resultStepCnt -= 20; if (resultStepCnt < 0) { break; }		// 経過カウント分減らし、マイナス値になったらbreakで抜ける(for()を抜けるだけ)
			}
			if (resultStepCnt < 0) { break; }		// マイナス値になったらbreakで抜ける

			sprintf(sz, "       %8d", score);
			DrawPosString(240, y, -1, GetColor(255, 255, 255), sz); y += size + pitch;
			resultStepCnt -= 60; if (resultStepCnt < 0) { break; }		// 経過カウント分減らし、マイナス値になったらbreakで抜ける

			// ここまで来たら次のstepに
			if (_resultStep == resultStepTarget) { _resultStep++; }
			break;	// while(true)を抜ける
		}
		allScore += score;
	}
	resultStepTarget++;

	if (resultStepNow >= resultStepTarget) {
		int itemNum = 4;					// アイテムの種類数
		int itemScore[] = { 30, 40, 80, 130 };	// アイテム1個の得点
		int itemGetCnt[] = { 4, 3, 0, 2 };	// アイテム取った数
		int score = 0;

		while (true) {	// 途中のbreakで抜けられるように入れる
			int resultStepCnt = _resultStepCnt; if (_resultStep != resultStepTarget) { resultStepCnt = 99999; }		// step処理が終わった場合、cntを最大値に
			size = 32; pitch = 4;  y = 300;

			SetFontSize(size);
			DrawPosString(100, y, -1, GetColor(255, 255, 255), "Items:"); y += size + pitch;
			resultStepCnt -= 60; if (resultStepCnt < 0) { break; }		// 経過カウント分減らし、マイナス値になったらbreakで抜ける

			// アイテムをひとつずつアイコン置いていく
			int x = 0;		// アイコンを描画する位置
			char szItemIcon[][8] = { "○", "▼", "◇", "★", };		// 文字でやってるけど、画像でも良い
			for (int i = 0; i < itemNum; i++) {
				while (itemGetCnt[i] > 0) {		// 取った数だけ描画
					PlaySE(SE_TICK_2);
					DrawPosString(240 + x, y, -1, GetColor(255, 255, 255), szItemIcon[i]);
					x += 32;	// アイコンの横幅
					score += itemScore[i];
					resultStepCnt -= 10; if (resultStepCnt < 0) { break; }		// 経過カウント分減らし、マイナス値になったらbreakで抜ける(while()を抜けるだけ)
					itemGetCnt[i]--;
				}
				if (resultStepCnt < 0) { break; }		// マイナス値になったらbreakで抜ける(for()を抜ける)
			}
			if (resultStepCnt < 0) { break; }		// マイナス値になったらbreakで抜ける
			y += size + pitch;

			sprintf(sz, "       %8d", score);
			DrawPosString(240, y, -1, GetColor(255, 255, 255), sz); y += size + pitch;
			resultStepCnt -= 60; if (resultStepCnt < 0) { break; }		// 経過カウント分減らし、マイナス値になったらbreakで抜ける

			// ここまで来たら次のstepに
			if (_resultStep == resultStepTarget) { _resultStep++; }
			break;	// while(true)を抜ける
		}
		allScore += score;
	}
	resultStepTarget++;

	if (resultStepNow >= resultStepTarget) {
		int timeCountUp = 2;	// 時間のカウントアップ値
		int timeScore = 10;		// 時間1の得点
		int timePoint = 66;		// 時間残った値
		int score = 0;

		while (true) {	// 途中のbreakで抜けられるように入れる
			int resultStepCnt = _resultStepCnt; if (_resultStep != resultStepTarget) { resultStepCnt = 99999; }		// step処理が終わった場合、cntを最大値に
			size = 32; pitch = 4;  y = 450;

			SetFontSize(size);
			DrawPosString(100, y, -1, GetColor(255, 255, 255), "Time:"); y += size + pitch;
			resultStepCnt -= 60; if (resultStepCnt < 0) { break; }		// 経過カウント分減らし、マイナス値になったらbreakで抜ける

			// 時間のカウントアップ
			int cnt = 0;
			while (cnt < timePoint) {
				cnt += timeCountUp;
				resultStepCnt -= 1; if (resultStepCnt < 0) { break; }		// 経過カウント分減らし、マイナス値になったらbreakで抜ける(while()を抜ける）
			}
			if (cnt > timePoint) { cnt = timePoint; }
			// このSEはカウントダウン中なら必ず鳴らす
			if (resultStepCnt < 0) {
				PlaySoundMem(_se[SE_TICK_1], DX_PLAYTYPE_BACK, TRUE);
			}

			sprintf(sz, "%3d x%3d =%5d", cnt, timeScore, cnt * timeScore);
			DrawPosString(240, y, -1, GetColor(255, 255, 255), sz); y += size + pitch;
			resultStepCnt -= 60; if (resultStepCnt < 0) { break; }		// 経過カウント分減らし、マイナス値になったらbreakで抜ける

			score += cnt * timeScore;

			// ここまで来たら次のstepに
			if (_resultStep == resultStepTarget) { _resultStep++; }
			break;	// while(true)を抜ける
		}
		allScore += score;
	}
	resultStepTarget++;

	if (resultStepNow >= resultStepTarget) {
		while (true) {	// 途中のbreakで抜けられるように入れる
			int resultStepCnt = _resultStepCnt; if (_resultStep != resultStepTarget) { resultStepCnt = 99999; }		// step処理が終わった場合、cntを最大値に
			size = 40; pitch = 4;  y = 600;

			SetFontSize(size);
			DrawPosString(100, y, -1, GetColor(255, 255, 255), "Total");
			resultStepCnt -= 60; if (resultStepCnt < 0) { break; }		// 経過カウント分減らし、マイナス値になったらbreakで抜ける

			// 全スコアを右詰め表示
			PlaySE(SE_TOTAL);
			sprintf(sz, "%d", allScore);
			DrawPosString(600, y, 1, GetColor(255, 255, 255), sz); y += size + pitch;
			resultStepCnt -= 60; if (resultStepCnt < 0) { break; }		// 経過カウント分減らし、マイナス値になったらbreakで抜ける

			// ここまで来たら次のstepに
			if (_resultStep == resultStepTarget) { _resultStep++; }
			break;	// while(true)を抜ける
		}
	}
	resultStepTarget++;

	// リザルトを最後まで表示したか
	_resultFinish = 0;
	if (resultStepNow >= resultStepTarget) {
		_resultFinish = 1;
	}

	SetFontSize(16);
	// 開発用
	DrawFormatString(0, 0 * 16, GetColor(255, 0, 0), "_resultStep = %d", _resultStep);
	DrawFormatString(0, 1 * 16, GetColor(255, 0, 0), "_resultStepCnt = %d", _resultStepCnt);
	DrawFormatString(0, 2 * 16, GetColor(255, 0, 0), "_resultFinish = %d", _resultFinish);


}
