// 独自計算ライブラリ
#include "mymath.h"

// radian→degree
float DegToRad(float deg) 
{
    return deg * static_cast<float>(PI) / 180.0f;		// 角度をdegreeからradianに変換
}

// degree→radian
float RadToDeg(float rad)
{
    return rad * 180.0f / static_cast<float>(PI);		// 角度をradianからdegreeに変換
}



// 当たり判定用。2つのboxが当たったかを判定
// 当たっていたら1, 当たっていなかったら0を返す
int IsHitBox(
	int x1, int y1, int w1, int h1,		// ひとつめのbox 左上(x,y), 大きさw,h
	int x2, int y2, int w2, int h2		// ふたつめのbox 左上(x,y), 大きさw,h
)
{
	if(x1 < x2 + w2 && x2 < x1 + w1		// x方向の判定
		&& y1 < y2 + h2 && y2 < y1 + h1		// y方向の判定
        && w1 != 0 && h1 != 0           // box1の大きさがある
        && w2 != 0 && h2 != 0           // box2の大きさがある
        )
	{
		// 2つのboxは当たっている
		return 1;
	}

	// 2つのboxは当たっていない
	return 0;
}


// 当たり判定用。2つの円が当たったかを判定
// 当たっていたら1, 当たっていなかったら0を返す
int IsHitCircle(
	int x1, int y1, int r1,		// ひとつめのcircle 中心(x,y), 半径r
	int x2, int y2, int r2		// ふたつめのcircle 中心(x,y), 半径r
)
{
	int w, h, r;
	w = x1 - x2;
	h = y1 - y2;
	r = r1 + r2;
	if(r * r > w * w + h * h)
    {
		return 1;
	}
	return 0;
}

int IsHitBoxCircle(
    int x1, int y1, int r1,          // circle 中心(cx,cy)
    int x2, int y2, int w2, int h2   //  左上(x,y), 大きさw,h
) 
{
	// 円の中心から矩形までの最短距離を計算
	int close_x = x1;
	int close_y = y1;

    //円の中心のx座標が矩形の範囲内にあるかチェック
    if(x1 < x2)
    {
		close_x = x2; //左側
    }
    else if(x1 > x2 + w2)
	{
        close_x = x2 + w2; //右側
    }

    //円の中心のy座標が矩形の範囲内にあるかチェック
    if(y1 < y2)
    {
        close_y = y2; //上側
    }
    else if(y1 > y2 + h2)
    {
        close_y = y2 + h2; //下側
    }

    //円の中心と最短点との距離を計算
	int dx = x1 - close_x;
	int dy = y1 - close_y;

    if(dx * dx + dy * dy < r1 * r1)
    {
        return 1; //当たっている
	}
	return 0; //当たっていない
}

#define TwoPI   (PI * 2.0f)
#define PIOver2 (PI / 2.0f)

// イージング
float EasingLinear(float cnt, float start, float end, float frames)
{
    return (end - start) * cnt / frames + start;
}
float EasingInQuad(float cnt, float start, float end, float frames)
{
    cnt /= frames;
    return (end - start) * cnt * cnt + start;
}
float EasingOutQuad(float cnt, float start, float end, float frames)
{
    cnt /= frames;
    return -(end - start) * cnt * (cnt - 2) + start;
}
float EasingInOutQuad(float cnt, float start, float end, float frames)
{
    cnt /= static_cast<float>(frames) / 2.0f; // 修正: doubleリテラルをfloatに
    if(cnt < 1)
    {
        return static_cast<float>((end - start) / 2.0f * cnt * cnt + start); // 修正: 2.0 → 2.0f
    }
    cnt--;
    return static_cast<float>(-(end - start) / 2.0f * (cnt * (cnt - 2) - 1) + start); // 修正: 2.0 → 2.0f
}
float EasingInCubic(float cnt, float start, float end, float frames)
{
    cnt /= static_cast<float>(frames);
    return (end - start) * cnt * cnt * cnt + start;
}
float EasingOutCubic(float cnt, float start, float end, float frames)
{
    cnt /= frames;
    cnt--;
    return static_cast<float>((end - start) * (cnt * cnt * cnt + 1) + start);
}
float EasingInOutCubic(float cnt, float start, float end, float frames) 
{
    cnt /= static_cast<float>(frames) / 2.0f;
    if(cnt < 1)
    {
        return static_cast<float>((end - start) / 2.0f * cnt * cnt * cnt + start);
    }
    cnt -= 2;
    return static_cast<float>((end - start) / 2.0f * (cnt * cnt * cnt + 2) + start);
}
float EasingInQuart(float cnt, float start, float end, float frames) 
{
    cnt /= frames;
    return (end - start) * cnt * cnt * cnt * cnt + start;
}
float EasingOutQuart(float cnt, float start, float end, float frames)
{
    cnt /= frames;
    cnt--;
    return -(end - start) * (cnt * cnt * cnt * cnt - 1) + start;
}
float EasingInOutQuart(float cnt, float start, float end, float frames) 
{
    cnt /= frames / 2.0f;
    if(cnt < 1)
    {
        return static_cast<float>((end - start) / 2.0f * cnt * cnt * cnt * cnt + start);
    }
    cnt -= 2;
    return static_cast<float>(-(end - start) / 2.0f * (cnt * cnt * cnt * cnt - 2) + start);
}
float EasingInQuint(float cnt, float start, float end, float frames) 
{
    cnt /= frames;
    return (end - start) * cnt * cnt * cnt * cnt * cnt + start;
}
float EasingOutQuint(float cnt, float start, float end, float frames) 
{
    cnt /= frames;
    cnt--;
    return (end - start) * (cnt * cnt * cnt * cnt * cnt + 1) + start;
}
float EasingInOutQuint(float cnt, float start, float end, float frames)
{
    cnt /= frames / 2.0f;
    if(cnt < 1)
    {
        return static_cast<float>((end - start) / 2.0f * cnt * cnt * cnt * cnt * cnt + start);
    }
    cnt -= 2;
    return static_cast<float>((end - start) / 2.0f * (cnt * cnt * cnt * cnt * cnt + 2) + start);
}
float EasingInSine(float cnt, float start, float end, float frames) 
{
    return static_cast<float>(-(end - start) * cos(cnt / frames * (PIOver2)) + end + start);
}
float EasingOutSine(float cnt, float start, float end, float frames) 
{
    return static_cast<float>((end - start) * sin(cnt / frames * PIOver2) + start);
}
float EasingInOutSine(float cnt, float start, float end, float frames)
{
    return static_cast<float>(-(end - start) / 2.0 * (cos(PI * cnt / frames) - 1) + start);
}
float EasingInExpo(float cnt, float start, float end, float frames) 
{
    return static_cast<float>((end - start) * pow(2.0, 10 * (cnt / frames - 1)) + start);
}
float EasingOutExpo(float cnt, float start, float end, float frames)
{
    return static_cast<float>((end - start) * (-pow(2.0, -10 * cnt / frames) + 1) + start);
}
float EasingInOutExpo(float cnt, float start, float end, float frames)
{
    cnt /= frames / 2.0f;
    if(cnt < 1) 
    {
        return static_cast<float>((end - start) / 2.0 * pow(2.0, 10 * (cnt - 1)) + start);
    }
    cnt--;
    return static_cast<float>((end - start) / 2.0 * (-pow(2.0, -10 * cnt) + 2) + start);
}
float EasingInCirc(float cnt, float start, float end, float frames) 
{
    cnt /= frames;
    return -(end - start) * static_cast<float>(sqrt(1 - cnt * cnt) - 1) + start;
}
float EasingOutCirc(float cnt, float start, float end, float frames)
{
    cnt /= frames;
    cnt--;
    return static_cast<float>((end - start) * sqrt(1 - cnt * cnt) + start);
}
float EasingInOutCirc(float cnt, float start, float end, float frames)
{
    cnt /= frames / 2.0f;
    if(cnt < 1)
    {
        return static_cast<float>(-(end - start) / 2.0 * (sqrt(1 - cnt * cnt) - 1) + start);
    }
    cnt -= 2;
    return static_cast<float>((end - start) / 2.0 * (sqrt(1 - cnt * cnt) + 1) + start);
}


// 範囲内を返す
float Clamp(float min_n, float max_n, float n)
{
    if(n <= min_n) { return min_n; }
    if(n >= max_n) { return max_n; }
    return n;
}
