/*****************************************************************//**
//* \file   gamemain.cpp
// * \brief  2Dスクロールアクションゲームのメインシーン
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
//
// * ここに変更したことを記述すること
 /*********************************************************************/

#include	"DxLib.h"

// jsonファイルを扱うために必要
#include "picojson.h"
#include <string>


//
// 定数・構造体定義
//

// 画面サイズ
#define	DISP_W		(1280)
#define	DISP_H		(720)

// マップのサイズ（チップ数）
int MAPSIZE_W;	// width
int MAPSIZE_H;	// height

// レイヤー数
int MAPSIZE_LAYER;	// 「<layer 」 の数を数える

// チップ画像の個数
// チップの個数
int CHIPCOUNT;		// tilecount
int CHIPCOUNT_W;		// columns
int CHIPCOUNT_H;		// 計算で出す

// チップのサイズ（pixel数）
int CHIPSIZE_W;
int CHIPSIZE_H;


// プレイヤーの速度（pixel数）
#define	PLAYER_SPEED_X	5

// キャラクタ構造体
struct CHARACTER
{
	int		type;		// キャラ種類
	int		x, y;		// 位置（ワールド座標）
	int		vx, vy;		// 描画時の位置差分
	int		g;			// 重力による加速値
	int		stand;		// 床フラグ。着地していたら1
	int		hit_x, hit_y, hit_w, hit_h;		// 当たり判定用位置（基点x,yからの差分）
};

// CHARACTER.typeに使う値
#define	CHARACTERTYPE_NONE		0	// キャラ無し(構造体未使用)
#define	CHARACTERTYPE_PLAYER	1	// プレイヤー
#define	CHARACTERTYPE_ENEMY_1	10	// 敵１


// キャラクタ最大数
#define	CHARACTER_MAX	10


// カメラ情報
struct CAMERAVIEW
{
	int	view_x, view_y;		// カメラ位置（画面左上）
};


//
// グローバル変数宣言
//

// マップデータ
int* nMap;

// 画像
int *cgChip;	// マップチップ
int cgBg;			// 背景
int cgPlayer;	// プレイヤー

// ゲーム情報
int gKey;			// キー入力の情報
int gTrg;			// トリガ入力の情報

// カメラ情報
struct CAMERAVIEW cv;

// キャラクタ
struct CHARACTER	chara[CHARACTER_MAX];


// Tiled-jsonデータロード
int		TiledJsonLoad(const char *jsonfile)
{
	//ファイルを開いてstringを取得する
	FILE* fp;
	errno_t err = fopen_s(&fp, jsonfile, "rb"); // バイナリモードで開く
	if (err != 0) {
		// ファイルが開けなかった場合のエラーハンドリング
		return -1;
	}

	//ファイルのサイズを取得
	fseek(fp, 0, SEEK_END); // ファイルの終端に移動
	int size = ftell(fp); // 現在のファイル位置を取得（これがファイルサイズ）
	fseek(fp, 0, SEEK_SET); // ファイルの先頭に戻る
	//メモリを確保する
	char* p; // ポインタ変数pを宣言
	p = new char[size + 1]; // ファイルサイズ+1のメモリを確保
	//メモリにデータを読み込む
	fread(p, 1, size, fp);
	//ファイルを閉じる
	fclose(fp);
	p[size] = '\0'; // 文字列の終端を設定（null文字）

	//読み込んだstringをjsonオブジェクト化にする
	picojson::value json; // picojson::value型の変数を宣言
	picojson::parse(json, p); // 文字列pをjsonにパース（解析）する
	picojson::object jsRoot = json.get<picojson::object>(); // jsonのルートオブジェクトを取得

	//パラメータをjsonから取得する
	MAPSIZE_W = (int)jsRoot["width"].get<double>();		// マップの横幅（チップ数）
	MAPSIZE_H = (int)jsRoot["height"].get<double>();		// マップの縦幅（チップ数）

	//タイルセット取得(1つのみ対応)
	picojson::array aTileSets = jsRoot["tilesets"].get<picojson::array>();	// タイルセットの配列を取得
	picojson::object jsTile = aTileSets[0].get<picojson::object>();	// 最初のタイルセットを取得
	CHIPCOUNT = (int)jsTile["tilecount"].get<double>();		// タイルの個数
	CHIPCOUNT_W = (int)jsTile["columns"].get<double>();	// タイルの横幅（チップ数）
	CHIPCOUNT_H = (CHIPCOUNT / CHIPCOUNT_W);	// タイルの縦幅（チップ数）//計算で出す
	CHIPSIZE_W = (int)jsRoot["tilewidth"].get<double>();	// タイルの横幅（pixel数）
	CHIPSIZE_H = (int)jsRoot["tileheight"].get<double>();	// タイルの縦幅（pixel数）
	std::string strChipFile = jsTile["image"].get<std::string>();	// タイルセット画像のファイル名


	//レイヤー情報の取得
	picojson::array aLayers = jsRoot["layers"].get<picojson::array>();	// レイヤーの配列を取得
	//マップの"tilelayer"レイヤー数を数える
	int layer;
	layer = 0;
	for (int i = 0; i < aLayers.size(); i++) {
		picojson::object jsLayyer = aLayers[i].get<picojson::object>();	// レイヤーオブジェクト(階層)を取得
		//レイヤー種類が「tilelayer」のものをカウントする
		if (jsLayyer["type"].get<std::string>() == "tilelayer") { // レイヤーの種類が"tilelayer"ならば
			layer++;	// レイヤー数をカウント
		}
	}
	MAPSIZE_LAYER = layer;	// レイヤー数を設定

	//レイヤー内データの取得
	nMap = new int[(int)(MAPSIZE_LAYER * MAPSIZE_W * MAPSIZE_H)];	// マップデータのメモリ確保
	layer = 0;
	for (int i = 0; i < aLayers.size(); i++) {
		picojson::object jsLayer = aLayers[i].get<picojson::object>();	// レイヤーオブジェクト(階層)を取得
		//レイヤー種類が「tilelayer」のものをカウントする
		if (jsLayer["type"].get<std::string>() == "tilelayer") {
			picojson::array aData = jsLayer["data"].get<picojson::array>();	// マップのデータを取得
			for (int y = 0; y < MAPSIZE_H; y++) {
				for (int x = 0; x < MAPSIZE_W; x++) {
					int layerstarat = MAPSIZE_W * MAPSIZE_H * layer; // レイヤーの開始位置を計算
					int index = y * MAPSIZE_W + x;	// マップデータのインデックス計算
					nMap[layerstarat + index] = (int)aData[index].get<double>();	// マップデータを取得
				}
			}
			layer++;	// レイヤー数をカウント
		}
	}

	//メモリ破棄
	delete[] p;	// 読み込んだ文字列のメモリを解放
	return 1;	// 成功を返す
}



// アプリの初期化
// 起動時に1回だけ実行される
void AppInit() {

	// 画像の読み込み
	cgBg = LoadGraph("res/platformer_BG.png");
	cgPlayer = LoadGraph("res/player.png");

	// jsonデータからマップデータをロードする
	TiledJsonLoad("res/platformer_simpleA.json");

	// チップ画像をロード
	cgChip = new int[CHIPCOUNT];		// マップチップ画像
	LoadDivGraph("res/platformer_simpleA_sheet.png", CHIPCOUNT, CHIPCOUNT_W, CHIPCOUNT_H, CHIPSIZE_W, CHIPSIZE_H, cgChip);

	// カメラ位置（画面左上）
	cv.view_x = 0;
	cv.view_y = 0;

	// キャラクタ全体初期化
	int i;
	for (i = 0; i < CHARACTER_MAX; i++)
	{
		chara[i].type = CHARACTERTYPE_NONE;
	}

	// プレイヤーを設定
	i = 0;
	chara[i].type = CHARACTERTYPE_PLAYER;
	chara[i].x = 32;		// 初期位置
	chara[i].y = 0;
	chara[i].vx = -15;		// (x,y)から描画開始する位置差分
	chara[i].vy = -47;
	chara[i].g = 0;
	chara[i].hit_x = -15;		// (x,y)からの当たり判定位置
	chara[i].hit_y = -47;
	chara[i].hit_w = 32;
	chara[i].hit_h = 48;
}


// アプリの解放
// 終了時に1回だけ実行される
void AppRelease() {
	//確保したメモリを開放する
	delete[] cgChip; 	// マップチップ画像のメモリ解放
	delete[] nMap;		// マップデータのメモリ解放
}





//
// フレーム処理。1フレームに1回ずつ実行される
//

// フレーム処理：入力
void FrameInput() {
	// キーの入力、トリガ入力を得る
	int keyold = gKey;
	gKey = GetJoypadInputState(DX_INPUT_KEY_PAD1);		// キー入力を取得
	// キーのトリガ情報生成（押した瞬間しか反応しないキー情報）
	gTrg = (gKey ^ keyold) & gKey;
}

// マップチップとの当たり判定
// 引数：
//   x,y = マップチップの位置(x,y) チップ単位
// 戻値：
//   0 : 当たり判定を行わない
//   0以外 : 当たり判定を行う（チップ番号を返す）
int CheckHitMapChip(int x, int y)
{
	// マップチップ位置はマップデータからはみ出ているか？
	if (0 <= x && x < MAPSIZE_W && 0 <= y && y < MAPSIZE_H)
	{	// はみでていない

		// マップチップIDが0以外は当たり判定を行う
		// 現在、レイヤーは考慮されていない
		int chip_no = nMap[y * MAPSIZE_W + x];

		// 当たるIDかどうかをチェック
		int idtable[] =
		{
			2, 3, 4, 7, 8,
			9, 10, 11, 12, 13, 14, 15, 16,
			20, 21, 22,
			-1		// 最後
		};
		int i = 0;
		while (idtable[i] != -1)
		{
			if (chip_no == idtable[i])
			{
				// 当たった
				return chip_no;
			}
			i++;
		}
	}

	// 当たっていない
	return 0;
}


// キャラとマップチップが当たったかの判定、および当たった場合の処理
// 引数：
//   i = キャラ番号
//   mx = Xの移動方向(マイナス:0:プラス)
//   my = Yの移動方向(マイナス:0:プラス)
// 戻値：
//   0 : 当たってない
//   1 : 当たった
int IsHitMapChip(int i, int mx, int my)
{
	int x, y;

	// キャラ矩形を作成する
	int l, t, r, b;		// 左上(left,top) - 右下(right,bottom)
	l = chara[i].x + chara[i].hit_x;
	t = chara[i].y + chara[i].hit_y;
	r = chara[i].x + chara[i].hit_x + chara[i].hit_w - 1;
	b = chara[i].y + chara[i].hit_y + chara[i].hit_h - 1;

	// キャラの左上座標～右下座標にあたるマップチップと、当たり判定を行う
	for (y = t / CHIPSIZE_H; y <= b / CHIPSIZE_H; y++)
	{
		for (x = l / CHIPSIZE_W; x <= r / CHIPSIZE_W; x++)
		{
			// (x,y)は、マップチップの座標（チップ単位）
			// この位置のチップは当たるか？
			int chip_no = CheckHitMapChip(x, y);
			if (chip_no != 0)
			{	// このチップと当たった。
				// X,Yの移動方向を見て、その反対方向に補正する
				if (mx < 0)
				{	// 左に動いていたので、右に補正
					chara[i].x = x * CHIPSIZE_W + CHIPSIZE_W - (chara[i].hit_x);
				}
				if (mx > 0)
				{	// 右に動いていたので、左に補正
					chara[i].x = x * CHIPSIZE_W - (chara[i].hit_x + chara[i].hit_w);
				}
				if (my > 0)
				{	// 下に動いていたので、上に補正
					chara[i].y = y * CHIPSIZE_H - (chara[i].hit_y + chara[i].hit_h);
				}
				if (my < 0)
				{	// 上に動いていたので、下に補正
					chara[i].y = y * CHIPSIZE_H + CHIPSIZE_H - (chara[i].hit_y);
				}
				// 当たったので戻る
				return 1;
			}
		}
	}

	// 当たらなかった
	return 0;
}

// フレーム処理：計算
void FrameProcess() {
	int i;

	// キャラクタの処理
	for (i = 0; i < CHARACTER_MAX; i++)
	{
		// 全キャラ共通処理
		if (chara[i].type != CHARACTERTYPE_NONE)
		{
			// 重力処理
			chara[i].g += 1;			// キャラの、重力による加速値を大きくする
			chara[i].y += chara[i].g;	// 重力による加速値の分だけ移動する
			chara[i].stand = 0;			// 床に当たってないことを前提に、床フラグリセット

			// 上下の当たり判定
			if (IsHitMapChip(i, 0, chara[i].g) != 0)
			{
				// 当たった。当たったのは床か？（重力値はプラスだったか？）
				if (chara[i].g > 0)
				{
					chara[i].stand = 1;	// 床に当たったのでフラグセット
				}
				chara[i].g = 0;		// 重力による加速値をリセット
			}
		}

		// キャラタイプによって処理が変わる
		if (chara[i].type == CHARACTERTYPE_PLAYER)
		{
			// プレイヤーの処理

			// キー入力で位置移動
			if (gKey & PAD_INPUT_LEFT)
			{
				chara[i].x -= PLAYER_SPEED_X;
				IsHitMapChip(i, -1, 0);		// 左に動いたので、x移動方向をマイナス指定
			}
			if (gKey & PAD_INPUT_RIGHT)
			{
				chara[i].x += PLAYER_SPEED_X;
				IsHitMapChip(i, 1, 0);		// 右に動いたので、x移動方向をプラス指定
			}

			// キー入力でジャンプ
			if (gTrg & PAD_INPUT_A)
			{	// ジャンプ（トリガ時のみ）
				// 床に立っているときのみ有効。床フラグで判断
				if (chara[i].stand == 1)
				{	// 重力値にマイナス値を入れる（これでジャンプする）
					chara[i].g = -16;
				}
			}

			// 主人公位置からのカメラ座標決定
			cv.view_x = chara[i].x - (DISP_W / 2);		// 画面の横中央にキャラを置く
			cv.view_y = chara[i].y - (DISP_H * 7 / 10);	// 画面の縦70%にキャラを置く

			// カメラがマップデータを超えないようにする
			if (cv.view_x < 0) { cv.view_x = 0; }
			if (cv.view_x > MAPSIZE_W * CHIPSIZE_W - DISP_W) { cv.view_x = MAPSIZE_W * CHIPSIZE_W - DISP_W; }
			if (cv.view_y < 0) { cv.view_y = 0; }
			if (cv.view_y > MAPSIZE_H * CHIPSIZE_H - DISP_H) { cv.view_y = MAPSIZE_H * CHIPSIZE_H - DISP_H; }
		}

	}
}

// フレーム処理：描画
void FrameDraw() {

	int x, y, layer, i;

	ClearDrawScreen();						// 画面を初期化する
	DrawGraph(0, 0 - cv.view_y, cgBg, FALSE);	// 背景

	for (layer = 0; layer < MAPSIZE_LAYER; layer++)
	{
		for (y = 0; y < MAPSIZE_H; y++)
		{
			for (x = 0; x < MAPSIZE_W; x++)
			{
				int layerstart = MAPSIZE_W * MAPSIZE_H * layer;
				int index = y * MAPSIZE_W + x;
				int pos_x = x * CHIPSIZE_W - cv.view_x;
				int pos_y = y * CHIPSIZE_H - cv.view_y;
				int chip_no = nMap[layerstart + index];
				// .tmxのcsv形式は、透明を0とし、画像のチップは[1]から始まる。
				// そのため、全体的に数値を-1する。透明は-1となるので、if判定を追加
				chip_no--;
				if (chip_no >= 0)
				{
					DrawGraph(pos_x, pos_y, cgChip[chip_no], TRUE);

					// 開発用：このチップは当たり判定を行うものか？
					if (CheckHitMapChip(x, y) != 0)
					{
						SetDrawBlendMode(DX_BLENDMODE_ALPHA, 64);		// 半透明描画指定
						DrawBox(pos_x, pos_y, pos_x + CHIPSIZE_W, pos_y + CHIPSIZE_H, GetColor(255, 0, 0), TRUE);	// 半透明の赤で当たり判定描画
						SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);		// 不透明描画指定
					}
				}
			}
		}
	}

	// キャラクタ
	for (i = 0; i < CHARACTER_MAX; i++)
	{
		// キャラタイプによって描画する画像を変える
		int cg = 0;
		if (chara[i].type == CHARACTERTYPE_PLAYER) { cg = cgPlayer; }

		// 描画する画像が指定されていたら、その画像を描画する
		if (cg != 0)
		{
			// カメラから見た座標に変更（ワールド座標→ビュー座標）
			int x, y;
			x = chara[i].x - cv.view_x;
			y = chara[i].y - cv.view_y;

			// 描画座標は、キャラ座標から(vx,vy)分ずらす必要がある
			DrawGraph(x + chara[i].vx, y + chara[i].vy, cg, TRUE);

			//// 開発用：キャラ位置に十字マーク
			//DrawLine(x - 4, y, x + 4, y, GetColor(255, 0, 0));	// 横線
			//DrawLine(x, y - 4, x, y + 4, GetColor(255, 0, 0));	// 縦線
			//DrawBox(x-30, y-50, x + CHIPSIZE_W, y + CHIPSIZE_H, GetColor(255, 0, 0), TRUE);	// 半透明の赤で当たり判定描画

		}
		
	}

	ScreenFlip();							// 裏画面の内容を表画面に反映させる
}


void GameMain()
{
	AppInit();	// 初期化

	// 1フレームループを組む ----------------------------------------------------------
	while (ProcessMessage() == 0)		// プログラムが終了するまでループ
	{
		FrameInput();	// 入力
		FrameProcess();	// 計算
		FrameDraw();	// 描画
	}

	AppRelease();	// 解放
}
