// 可合成的函數: 放進線段樹 / Sparse Table 做區間合成
// f(x) = min(hi, max(lo, x + a)), 需 lo <= hi
// 加值、夾在 [0, H]、取 max/min 都是它的特例
struct F {
    int a = 0, lo = -INF, hi = INF; // 預設為恆等函數
    int operator()(int x) const {
        return min(hi, max(lo, x + a));
    }
};
int clampv(int x, int lo, int hi) { return min(hi, max(lo, x)); }
F comp(F f, F g) { // 先 f 再 g: g(f(x))
    return {f.a + g.a, clampv(f.lo + g.a, g.lo, g.hi),
            clampv(f.hi + g.a, g.lo, g.hi)};
}
// 例: 過第 i 段 h = min(H, max(0, h + D[i])) 就是 F{D[i], 0, H}
// 仿射 f(x) = ax + b: 先 f 再 g = {g.a * f.a, g.a * f.b + g.b}
// 注意合成不交換: 線段樹 pull 時左子樹先、右子樹後
