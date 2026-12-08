// 調和級數枚舉倍數: for(d = 1..V) for(k = d; k <= V; k += d)
// 總共 V (1 + 1/2 + ... + 1/V) = O(V log V) 次
// 1. gcd 恰為 d 的數對 (i < j) 個數, 值域 V, O(V log V)
// m = d 的倍數有幾個, f[d] = C(m, 2) - f[2d] - f[3d] - ...
// 延伸: sum gcd(a_i, a_j) = sum d * f[d]; lcm 用 a*b / gcd 拆
int cnt[MAXN], f[MAXN]; // cnt[x] = x 出現幾次
void gcd_pairs(int V) {
    for(int d = V; d >= 1; d--) {
        int m = 0;
        for(int k = d; k <= V; k += d) m += cnt[k];
        f[d] = m * (m - 1) / 2;
        for(int k = 2 * d; k <= V; k += d) f[d] -= f[k];
    }
}
// 2. 每個數的約數個數 / 約數和 / 約數列表 (篩法), O(V log V)
int dcnt[MAXN], dsum[MAXN];
void divisor_sieve(int V) {
    for(int d = 1; d <= V; d++)
        for(int k = d; k <= V; k += d)
            dcnt[k]++, dsum[k] += d;
}
// 3. 有幾個 x 在 [1, n] 和 m 互質: 對 m 的質因數排容 (見 PIE)
// 4. 1..n 中 gcd(i, n) == d 的個數 = phi(n / d)
// sum_{i=1}^{n} gcd(i, n) = sum_{d | n} d * phi(n / d)
