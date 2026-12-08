// 期望 DP: 設 E[x] = 從狀態 x 到終點的期望步數, 由終點往回推
// E[終點] = 0, E[x] = 1 + sum p(x -> y) * E[y]
// 有自環 (留在 x 的機率 p0):
// E[x] = (1 + sum_{y != x} p E[y]) / (1 - p0)
// 取模: a / b 寫成 a * mpow(b, MOD - 2, MOD) (MOD 為質數)
// 輸出最簡分數: 用 Gauss 的 Frac (__int128) 或自己約 gcd
// 期望線性: E[X + Y] = E[X] + E[Y] (不必獨立), 常拆成每個元素的貢獻
// 機率題: P[x] = 從起點到 x 的機率, 由起點往前推
// 1. 骰子 1..m 等機率, 從 0 累加, 總和 >= n 就停, 期望擲幾次
int dice(int n, int m) { // O(n), 用後綴和
    vector<int> E(n + m + 1, 0), suf(n + m + 2, 0);
    int im = mpow(m, MOD - 2, MOD);
    for(int x = n - 1; x >= 0; x--) {
        int s = (suf[x + 1] - suf[x + m + 1] + MOD) % MOD;
        E[x] = (1 + s * im) % MOD; // 1 + E[x+1..x+m] / m
        suf[x] = (suf[x + 1] + E[x]) % MOD;
    }
    return E[0];
}
// 2. 集郵: n 種卡片, 每次隨機抽一張, 期望抽幾次才集滿 (自環範例)
// 已有 k 種: E[k] = 1 + (k / n) E[k] + ((n - k) / n) E[k + 1]
// => E[k] = n / (n - k) + E[k + 1]
int coupon(int n) {
    int E = 0;
    for(int k = n - 1; k >= 0; k--)
        E = (E + n % MOD * mpow(n - k, MOD - 2, MOD)) % MOD;
    return E;
}
