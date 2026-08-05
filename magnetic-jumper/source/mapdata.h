#pragma once	// .hの先頭に記述。#includeでこのファイルを何度読み込みしても、1度しか読み込まない
#include "DxLib.h"		// VECTORやMATRIXを定義として使うため、.hに入れておく
#include <vector>
#include <string>
#include <map>
#include <unordered_map>
#include "TiledMap.h"

//class Plyaer;

namespace tiled { class TiledLayer; }

class MapData
{
public:
	MapData();			// コンストラクタ
	virtual ~MapData();	// デストラクタ
	void	Process();	// マップデータ処理, 毎フレーム呼ぶ
	void	Draw(MATRIX mView);		// マップ描画
	void	DrawLayer(MATRIX mView, const tiled::TiledLayer layer);		// レイヤー描画

	// 当たり判定関連
	int		CheckHitMapChip(int x, int y);	// 指定位置のチップが当たり判定ありか？
	int		CheckHitChip(int chip_no);		// 指定のチップIDが当たり判定ありか？
	int		GetCollisionType(int chip_no);	// 指定のチップIDの当たり判定タイプを取得

	struct HITSLIDE
	{
		int	hit;				// 当たっていれば1、当たっていないければ0
		int	slide_x, slide_y;	// 当たっている場合、ずらすべき値
	};

	HITSLIDE IsHitBox(int box_x, int box_y, int box_w, int box_h, int move_x, int move_y);	// 指定のboxがmove_x,move_yに移動していた場合、マップチップに当たるか？

	int HitMapChipInCollision(int l, int t, int r, int b, int chip_no, int x, int y, int& hl, int& ht, int& hr, int& hb);
	HITSLIDE PushHitMapChip(int box_x, int box_y, int box_w, int box_h, int move_x, int move_y, int chip_no, int x, int y);

	bool	Load(const std::string path);
	void	SetMap(tiled::TiledMap* map) { _tiledMap = map; }

	// worldのサイズを取得(pixel単位)
	int	GetWorldSizeW() { return _tiledMap->tilewidth * _tiledMap->width; }
	int	GetWorldSizeH() { return _tiledMap->tileheight * _tiledMap->height; }

	int GetTileSize() const { return _tiledMap ? _tiledMap->tilewidth : 64; }
	int GetTileSizeH() const { return _tiledMap ? _tiledMap->tileheight : 64; }

	// 新規追加: 指定座標・レイヤー番号のタイルIDを取得
	int GetTileAt(int x, int y, int layerNo) const;

	void SetChip(int x, int y, int chipNo); // タイル変更用関数追加

	// --- 動く床関連 ---
	void InitMovingFloors();
	void UpdateMovingFloors();
	int GetMovingFloorOffset(int tileX, int tileY);

	// 追加: マップの幅と高さを取得
	int GetMapWidth() const;
	int GetMapHeight() const;

	// advanceFrames: 何フレームごとに次コマへ進めるか（SceneGameMain等から自由に設定）
	bool RegisterExternalChipAnimation(int targetGid,
		const std::string& filepath,
		int allNum,
		int xDiv, int yDiv,
		int width, int height,
		int advanceFrames);
	bool UnregisterExternalChipAnimation(int targetGid);
	bool SetExternalChipAnimationSpeed(int targetGid, int advanceFrames);
	
	// チップアニメーションの定義を指定
	void AddChipAnimation(int gId, int drawId, int viewcnt);
	void ClearChipAnimation();

	// イベントBOX関連
	struct EVENTBOX
	{
		std::string name;	// イベントボックスの名前
		int x, y;	        // イベントボックスの位置
		int w, h;		    // イベントボックスのサイズ

		// カスタムプロパティ
		int type;		    // イベントタイプ
		int enable;	        // 0:無効、1:有効

	};
	std::vector<EVENTBOX> _eventBox;	// イベントBOXリスト
	int GetEventBoxNum() { return (int)_eventBox.size(); }
	EVENTBOX GetEventBox(int index) { return _eventBox[index]; }
	int GetEventBoxEnable(int index) { return _eventBox[index].enable; }
	void SetEventBoxEnable(int index, int enable) { _eventBox[index].enable = enable; }
	void SetChipCollisionType(int chip_id, int new_type);

protected:
	std::vector<std::vector<int>> _cgChipList;		// チップ画像
	tiled::TiledMap* _tiledMap;

	// 動く床の状態管理
	struct MovingFloorState
	{
		int baseY;
		int offsetY;
		int direction;
	};
	std::map<std::pair<int,int>, MovingFloorState> _movingFloors;

private:
	struct TilesetInfo
	{
		const tiled::TiledTileset& tileset;
		const std::vector<int>& cgChip;
	};

	TilesetInfo GetTilesetInfo(const int gid);
	bool LoadTileset(const std::string path, const tiled::TiledTileset& tileset);
	//アニメーション用
	int _frameCnt;
	typedef struct 
	{
		int		drawId;		// 書き換えるチップID
		int		viewcnt;	// 表示するフレーム数
	} CHIPANIMATION_TIMELINE;

	typedef struct
	{
		int		gId;		// アニメするチップID(Tiledベース)
		std::vector<CHIPANIMATION_TIMELINE> timeline;	// アニメーションのタイムライン
		int		pos;	// 今のタイムライン位置
		int		cnt;	// 今のフレーム数
	} CHIPANIMATION;

	std::vector<CHIPANIMATION> _chipAnimation;
	struct ExternalAnim {
		std::vector<int> handles; // 分割ハンドル配列
		int cur = 0;              // 現在コマ
		int wait = 0;             // 待機カウンタ
		int advance = 3;          // 何フレームごとに次コマへ
	};
	std::unordered_map<int, ExternalAnim> _externalAnim;
	
};

