#include "DxLib.h"
#include "winmain.h"
#include "gamemain.h"
#include "MapData.h"
#include "mydraw.h"

static void InitChipCollision96();

MapData::MapData()
{
	_tiledMap = nullptr;
	_frameCnt = 0;
	// 追加: 96x96コリジョンマスク初期化（1回だけ）
	InitChipCollision96();
}

MapData::~MapData() 
{
	for (int i = 0; i < _cgChipList.size(); i++)
	{
		for (int j = 0; j < _cgChipList[i].size(); j++) 
		{
			DeleteGraph(_cgChipList[i][j]);
		}
	}

	if(_tiledMap != nullptr)
	{
		delete _tiledMap;
		_tiledMap = nullptr;
	}
}
// マップデータ処理, 毎フレーム呼ぶ
void	MapData::Process()
{
	_frameCnt++;	// アニメーション用カウンタを進める

	// チップアニメーションの処理
	for (int i = 0; i < _chipAnimation.size(); i++)
	{
		_chipAnimation[i].cnt++;
		if(_chipAnimation[i].cnt >= _chipAnimation[i].timeline[_chipAnimation[i].pos].viewcnt)
		{
			// 次のタイムラインへ
			_chipAnimation[i].cnt = 0;
			_chipAnimation[i].pos++;
			if(_chipAnimation[i].pos >= _chipAnimation[i].timeline.size()) 
			{
				_chipAnimation[i].pos = 0;	// 最初に戻る
			}
		}
	}
	for (auto& kv : _externalAnim)
	{
		auto& ea = kv.second;
		if(ea.handles.empty()) continue;
		ea.wait++;
		if(ea.wait >= ea.advance)
		{
			ea.wait = 0;
			ea.cur = (ea.cur + 1) % static_cast<int>(ea.handles.size());
		}
	}
}

void MapData::ClearChipAnimation() 
{
	_chipAnimation.clear();
	_frameCnt = 0;
}

// マップ描画
void MapData::Draw(MATRIX mView) 
{
	if(_tiledMap == nullptr || _tiledMap->layers.size() == 0 || _tiledMap->tilesets.size() == 0) 
	{
		return;
	}

	for (auto& layer : _tiledMap->layers)
	{
		DrawLayer(mView, layer);
	}
}

void MapData::DrawLayer(MATRIX mView, const tiled::TiledLayer layer)
{
    int x, y;
    for (y = 0; y < layer.height; y++)
	{
        for (x = 0; x < layer.width; x++) 
		{
            int gid = layer.data[y * layer.width + x];	// 0は透明, 1から Tileset の GID になる

            if(gid > 0)
			{
				// アニメーション判定
				for (int i = 0; i < _chipAnimation.size(); i++)
				{
					if(_chipAnimation[i].gId == gid)
					{
						// アニメーション対象のチップ
						gid = _chipAnimation[i].timeline[_chipAnimation[i].pos].drawId;
						break;
					}
				}
                auto info = GetTilesetInfo(gid);
                auto& tileset = info.tileset;
                auto& cgChip = info.cgChip;
                auto index = gid - tileset.firstgid - 1;

                VECTOR world = VGet(static_cast<float>(x * tileset.tilewidth), static_cast<float>(y * tileset.tileheight), 0.0f);
                // 動く床ならoffsetY分だけY座標を加算
                int chipNo = gid;
                auto it = _movingFloors.find({x, y});
                if(chipNo == 7 || chipNo == 8) 
				{
                    if(it != _movingFloors.end())
					{
                        world.y += it->second.offsetY;
                    }
                }
                // 画像の中心をworld座標とするので、サイズ/2だけずらす
                world.x += tileset.tilewidth / 2;
                world.y += tileset.tileheight / 2;
				auto ext = _externalAnim.find(gid);
				if(ext != _externalAnim.end())
				{
					const auto& ea = ext->second;
					if(!ea.handles.empty())
					{
						int cur = ea.cur % static_cast<int>(ea.handles.size());
						int h = ea.handles[cur];
						if(h != -1)
						{
							// タイルサイズにフィットさせて描画
							MyDrawModiGraph(mView, world, 1.f, 0.f, tileset.tilewidth, tileset.tileheight, h);
							continue; // 通常タイル描画はスキップ
						}
					}
				}
                MyDrawModiGraph(mView, world, 1.f, 0.f, tileset.tilewidth, tileset.tileheight, cgChip[index]);
            }
        }
    }
}

MapData::TilesetInfo MapData::GetTilesetInfo(const int gid)
{
	auto num = 0;

	for (auto& tileset : _tiledMap->tilesets)
	{
		auto min = tileset.firstgid;
		auto max = min + tileset.tilecount - 1;

		if(min <= gid && gid <= max)
		{
			return { tileset, _cgChipList[num] };
		}

		++num;
	}

	// 本当はエラーだが、とりあえず最初の Tileset を返す
	return { _tiledMap->tilesets[0], _cgChipList[0] };
}

// チップアニメーションを外から設定
void MapData::AddChipAnimation(int gId, int drawId, int viewcnt)
{
	while (true)
	{
		// すでに登録されているか？
		for (int i = 0; i < _chipAnimation.size(); i++) 
		{
			if(_chipAnimation[i].gId == gId)
			{
				// すでに登録されているので、タイムラインを追加する
				CHIPANIMATION_TIMELINE tl;
				tl.drawId = drawId;
				tl.viewcnt = viewcnt;
				_chipAnimation[i].timeline.push_back(tl);
				return;
			}
		}
		// 新規登録
		CHIPANIMATION ca;
		ca.gId = gId;
		ca.pos = 0;
		ca.cnt = 0;
		ca.timeline.clear();
		_chipAnimation.push_back(ca);
	}	// 新規登録したので、もう一度ループして登録する
}
// 複数の Tileset に対応したロード
bool MapData::Load(const std::string path)
{
	// マップ切替時にランタイム状態をクリア
	ClearChipAnimation();
	_movingFloors.clear();
	if(_tiledMap == nullptr || _tiledMap->tilesets.size() == 0) 
	{
		return false;
	}
	for (auto& tileset : _tiledMap->tilesets)
	{
		if(!LoadTileset(path, tileset))
		{
			return false;
		}
	}

	for (auto& obj : _tiledMap->objects)
	{
		if(obj.className == "talk")
		{
			EVENTBOX eb;
			eb.name = obj.name;
			eb.x = obj.x;
			eb.y = obj.y;
			eb.w = obj.width;
			eb.h = obj.height;
			eb.enable = 0;	// 最初は有効
			if(obj.visible)
			{
				eb.enable = 1;	// visibleがtrueなら有効
			}
			// カスタムプロパティ
			eb.type = obj.EventType;
			_eventBox.push_back(eb);	// debug:ここにbreakpointをおいて確認しよう
		}
	}

	return true;
}

bool MapData::LoadTileset(const std::string path, const tiled::TiledTileset& tileset)
{
	std::vector<int> cgChip;

	// vector の数を指定する
	cgChip.resize(tileset.tilecount);

	// マップチップの読み込み
	auto ret = LoadDivGraph((path + tileset.image).c_str(), // string から文字列に変換
		tileset.tilecount,
		tileset.columns,
		tileset.tilecount / tileset.columns,
		tileset.tilewidth,
		tileset.tileheight,
		cgChip.data()); // vector からポインタに変換

	if(-1 != ret)
	{
		_cgChipList.emplace_back(cgChip);
		return true;
	}

	return false;
}
bool MapData::RegisterExternalChipAnimation(int targetGid,
	const std::string& filepath,
	int allNum,
	int xDiv, int yDiv,
	int width, int height,
	int advanceFrames)
{
	// 既存があれば破棄
	UnregisterExternalChipAnimation(targetGid);

	ExternalAnim ea;
	ea.handles.resize(allNum, -1);
	ea.cur = 0;
	ea.wait = 0;
	ea.advance = (advanceFrames > 0 ? advanceFrames : 1);

	// そのまま試行
	int ret = LoadDivGraph(filepath.c_str(), allNum, xDiv, yDiv, width, height, ea.handles.data());
	if(ret == -1) {
		std::string alt = filepath;
		ret = LoadDivGraph(alt.c_str(), allNum, xDiv, yDiv, width, height, ea.handles.data());
	}
	if(ret == -1) {
		ea.handles.clear();
		return false;
	}

	_externalAnim[targetGid] = std::move(ea);
	return true;
}

bool MapData::UnregisterExternalChipAnimation(int targetGid)
{
	auto it = _externalAnim.find(targetGid);
	if(it == _externalAnim.end()) return false;
	for (int h : it->second.handles) {
		if(h != -1) DeleteGraph(h);
	}
	_externalAnim.erase(it);
	return true;
}
bool MapData::SetExternalChipAnimationSpeed(int targetGid, int advanceFrames)
{
	auto it = _externalAnim.find(targetGid);
	if(it == _externalAnim.end()) return false;
	it->second.advance = (advanceFrames > 0 ? advanceFrames : 1);
	return true;
}

typedef struct
{
	int		id;
	int		collisionType;		// -1:コリジョンなし, 0:通常rect, 1～: _chipCollision[]のデータを使う
} CHIPCOLLISIONTYPE;
static CHIPCOLLISIONTYPE _chipCollisonType[] =
{
	// ID(Tiliedベース), collisionType
	{ 2,  1},
	{ 3,  1},
	{ 4,  1},
	{ 5,  1},
	{ 6,  2},
	{ 7,  2},
	{ 8,  2},
	{ 10, 2},
	{ 11, 2},
	{ 12, 2},
	{ 13, 2},
	{ 14, 2},
	{ 15, 2},
	{ 16, 2},
	{ 19, 1},
	{ 20, 1},
	{ 21, 1},
	{ 22, 1},
	{ 23, 1},
	{ 24, 1},
	{ 25, 1},
	{ 26, 1},
	{ 27, 1},
	{ 68, 0},
	{ 69, 0},

	{ -1, },	// 最後は-1
};

// pixel単位のコリジョン（種類×高さ×幅）
// 種類は安全のため 3 スロット用意（どれも同じ形状で埋める）
static char _chipCollision[3][96][96]; // 全ゼロ初期化

// 上部4/5が1になる96x96マスクを1回だけ初期化
static void InitChipCollision96()
{
	static int s_inited = 0;
	if(s_inited != 0) return;

	const int W = 96;
	const int H = 96;
	const int filledRows45 = (H * 4) / 5; // 上から4/5を1に
	const int filledRows12 = H / 2;       // 上から1/2を1に（配列[1]用）

	for (int y = 0; y < H; ++y)
	{
		char v45 = 0;
		if(y < filledRows45) { v45 = 1; }

		char v12 = 0;
		if(y < filledRows12) { v12 = 1; }

		for (int x = 0; x < W; ++x)
		{
			_chipCollision[0][y][x] = v45; // 種別0: 上4/5 = 1
			_chipCollision[1][y][x] = v12; // 種別1: 上1/2 = 1
			_chipCollision[2][y][x] = v45; // 種別2: 上4/5 = 1
		}
	}
	s_inited = 1;
}
constexpr int MOVE_SPEED = 1;
constexpr int MOVE_RANGE = 60;

// 指定のチップIDの当たり判定情報を取得
int		MapData::GetCollisionType(int chip_no)
{
	int i = 0;
	while (_chipCollisonType[i].id != -1)
	{
		if(chip_no == _chipCollisonType[i].id)
		{
			// 当たった
			return _chipCollisonType[i].collisionType;
		}
		i++;
	}
	// 当たらず
	return -1;
}


// 指定のチップIDが当たり判定ありか？
int		MapData::CheckHitChip(int chip_no)
{
	if(GetCollisionType(chip_no) != -1)
	{
		// 当たった
		return chip_no;
	}

	// 当たっていない
	return 0;
}

// マップチップとの当たり判定
// 引数：
//   x,y = マップチップの位置(x,y) チップ単位
// 戻値：
//   0 : 当たり判定を行わない
//   0以外 : 当たり判定を行う（チップ番号を返す）
int MapData::CheckHitMapChip(int x, int y)
{
	auto& layer = _tiledMap->layers[0];

	// マップチップ位置はマップデータからはみ出ているか？
	if(0 <= x && x < layer.width && 0 <= y && y < layer.height)
	{	// はみでていない

		// マップチップIDが0以外は当たり判定を行う
		// 現在、レイヤーは考慮されていない
		int chip_no = layer.data[y * layer.width + x];
		return CheckHitChip(chip_no);
	}

	// 当たっていない
	return 0;
}

// マップチップ内コリジョンへのヒット位置チェック
int MapData::HitMapChipInCollision(int l, int t, int r, int b, int chip_no, int x, int y, int& hl, int& ht, int& hr, int& hb)
{
	auto& tileset = _tiledMap->tilesets[0];
	int colType = GetCollisionType(chip_no) - 1;		// 0はrectなので、-1して_chipCollision[] に合わせる

	// マップチップマスの矩形を作成する
	int cl, ct, cr, cb;
	cl = x * tileset.tilewidth;
	ct = y * tileset.tileheight;
	cr = x * tileset.tilewidth + tileset.tilewidth - 1;
	cb = y * tileset.tileheight + tileset.tileheight - 1;

	// キャラ矩形を、判定するマップチップマスと重なる場所に限定する
	int sl, st, sr, sb, sw, sh;		// 重なるところ計算用
	sl = max(l, cl);
	st = max(t, ct);
	sr = min(r, cr);
	sb = min(b, cb);
	sw = sr - sl;
	sh = sb - st;
	if(sw < 0 || sh < 0)
	{
		// 重なっていない
		return 0;
	}
	int il, it, ir, ib;				// 重なったleft,top,right,bottom (ワールド座標)
	il = sl;
	it = st;
	ir = sl + sw;
	ib = st + sh;

	// ワールド座標の(il,it)-(ir,ib)を、マス内の位置に変換する
	int ml, mt, mr, mb;
	ml = il % tileset.tilewidth;
	mt = it % tileset.tileheight;
	mr = ir % tileset.tilewidth;
	mb = ib % tileset.tileheight;

	// コリジョンデータ内にヒット(0以外)があるかを確認
	int hit = 0;
	hl = -1; ht = -1; hr = -1; hb = -1;		// ヒットがあった場所の最小と最大を保存する
	for (int yy = mt; yy <= mb; yy++) 
	{
		for (int xx = ml; xx <= mr; xx++)
		{
			if(_chipCollision[colType][yy][xx] != 0) 
			{
				hit = 1;
				if(hl == -1 || hl > xx) { hl = xx; }
				if(hr == -1 || hr < xx) { hr = xx; }
				if(ht == -1 || ht > yy) { ht = yy; }
				if(hb == -1 || hb < yy) { hb = yy; }
			}
		}
	}

	return hit;
}


// マップチップに対しての押し出し処理
MapData::HITSLIDE MapData::PushHitMapChip(int box_x, int box_y, int box_w, int box_h, int move_x, int move_y, int chip_no, int x, int y) 
{
	auto& tileset = _tiledMap->tilesets[0];
	HITSLIDE hitSlide;
	hitSlide.hit = 0;
	hitSlide.slide_x = 0;
	hitSlide.slide_y = 0;

	int colType = GetCollisionType(chip_no) - 1;		// 0はrectなので、-1して_chipCollision[] に合わせる

	if(colType == -1)
	{
		// rect押し出し
		// X,Yの移動方向を見て、その反対方向に補正する
		if(move_x < 0)
		{	// 左に動いていたので、右に補正
			hitSlide.slide_x = x * tileset.tilewidth + tileset.tilewidth - (box_x);
		}
		if(move_x > 0)
		{	// 右に動いていたので、左に補正
			hitSlide.slide_x = x * tileset.tilewidth - 1 - (box_x + box_w);
		}
		if(move_y > 0)
		{	// 下に動いていたので、上に補正
			hitSlide.slide_y = y * tileset.tileheight - 1 - (box_y + box_h);
		}
		if(move_y < 0)
		{	// 上に動いていたので、下に補正
			hitSlide.slide_y = y * tileset.tileheight + tileset.tileheight - (box_y);
		}
		// 当たったので戻る
		hitSlide.hit = 1;
		return hitSlide;
	}
	else if(colType >= 0) 
	{
		// pixel単位押し出し

		// 矩形を作成する
		int l, t, r, b;		// 左上(left,top) - 右下(right,bottom)
		l = box_x;
		t = box_y;
		r = box_x + box_w;
		b = box_y + box_h;

		// マップチップ内コリジョンへのヒット位置チェック
		int hl, ht, hr, hb;		// ヒットがあった場所の最小と最大を保存する
		int hit = HitMapChipInCollision(l, t, r, b, chip_no, x, y, hl, ht, hr, hb);

		if(hit == 1) 
		{
			// 当たる。ヒットがあった場所を使って押し出し処理をする
			// X,Yの移動方向を見て、その反対方向に補正する
			// +1をしているのは、hl,ht,hr,hbは「ヒットがある場所」なので、当たらないギリギリに移動させるため
			if(move_x < 0)
			{	// 左に動いていたので、右に補正
				hitSlide.slide_x = x * tileset.tilewidth + hr + 1 - (box_x);
			}
			if(move_x > 0)
			{	// 右に動いていたので、左に補正
				hitSlide.slide_x = x * tileset.tilewidth + hl - 1 - (box_x + box_w);
			}
			if(move_y > 0)
			{	// 下に動いていたので、上に補正
				hitSlide.slide_y = y * tileset.tileheight + ht - 1 - (box_y + box_h);
			}
			if(move_y < 0)
			{	// 上に動いていたので、下に補正
				hitSlide.slide_y = y * tileset.tileheight + hb + 1 - (box_y);
			}
			// 当たったので戻る
			hitSlide.hit = 1;
			return hitSlide;
		}
	}

	return hitSlide;
}




// 指定のboxがmove_x,move_yに移動していた場合、マップチップに当たるか？
// boxはpixel単位
// move_x, move_yはpixel単位
MapData::HITSLIDE MapData::IsHitBox(int box_x, int box_y, int box_w, int box_h, int move_x, int move_y)
{
	HITSLIDE hitSlide;
	hitSlide.hit = 0;
	hitSlide.slide_x = 0;
	hitSlide.slide_y = 0;

	int x, y;
	// 矩形を作成する
	int l, t, r, b;		// 左上(left,top) - 右下(right,bottom)
	l = box_x;
	t = box_y;
	r = box_x + box_w;
	b = box_y + box_h;

	auto& tileset = _tiledMap->tilesets[0];

	// boxの左上座標～右下座標にあたるマップチップと、当たり判定を行う
	for (y = t / tileset.tileheight; y <= b / tileset.tileheight; y++)
	{
		for (x = l / tileset.tilewidth; x <= r / tileset.tilewidth; x++)
		{
			// (x,y)は、マップチップの座標（チップ単位）
			// この位置のチップは当たるか？
			int chip_no = CheckHitMapChip(x, y);
			if(chip_no != 0)
			{	// このチップと当たった。押し出し処理を呼び出す
				hitSlide = PushHitMapChip(box_x, box_y, box_w, box_h, move_x, move_y, chip_no, x, y);
				if(hitSlide.hit != 0) 
				{
					// 当たったので戻る
					hitSlide.hit = 1;
					return hitSlide;
				}
			}
		}
	}

	// 当たらなかった
	return hitSlide;
}

int MapData::GetMapWidth() const
{
	if(_tiledMap && !_tiledMap->layers.empty())
	{
		return _tiledMap->layers[0].width;
	}
	return 0;
}

int MapData::GetMapHeight() const
{
	if(_tiledMap && !_tiledMap->layers.empty())
	{
		return _tiledMap->layers[0].height;
	}
	return 0;
}

void MapData::SetChip(int x, int y, int chipNo)
{
	if(_tiledMap == nullptr || _tiledMap->layers.size() == 0) { return; }
    auto& layer = _tiledMap->layers[0];
    if(0 <= x && x < layer.width && 0 <= y && y < layer.height)
	{
        layer.data[y * layer.width + x] = chipNo;
    }
}

// --- 動く床初期化 ---
void MapData::InitMovingFloors()
{
	_movingFloors.clear(); // 切替ごとに再構築
	if(!_tiledMap || _tiledMap->layers.size() == 0) return;
	auto& layer = _tiledMap->layers[0];
	int width = layer.width;
	int height = layer.height;
	int tileSize = GetTileSize();
	for (int y = 0; y < height; ++y)
	{
		for (int x = 0; x < width; ++x)
		{
			int chipNo = layer.data[y * width + x];
			if(chipNo == 7 || chipNo == 8) {
				_movingFloors[{x, y}] = { y * tileSize, 0, 1 };
			}
		}
	}
}

// --- 動く床の座標更新 ---
void MapData::UpdateMovingFloors() 
{
    for (auto& kv : _movingFloors)
	{
        auto& state = kv.second;
        // ゆっくり上下移動（1px/frame, 60px往復）
        state.offsetY += state.direction;
        if(state.offsetY > 60) state.direction = -1;
        if(state.offsetY < 0) state.direction = 1;
    }
}

// --- 動く床のこのフレームの上下移動量を返す ---
int MapData::GetMovingFloorOffset(int tileX, int tileY)
{
    auto it = _movingFloors.find({tileX, tileY});
    if(it != _movingFloors.end())
	{
        return it->second.offsetY;
    }
    return 0;
}









