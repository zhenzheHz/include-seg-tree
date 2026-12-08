// 需要 mpow. init(2n) 後可用 catalan(n)
// n 到 1e7: 陣列開 1e7+5 (約 160MB)
// 改用 int32_t 存可省一半, 但要先轉 int 再相乘
static constexpr int MOD = 1e9 + 7;
int fac[MAXN], ifac[MAXN];
void init(int n) {
    fac[0] = 1;
    for(int i = 1; i <= n; i++) fac[i] = fac[i - 1] * i % MOD;
    ifac[n] = mpow(fac[n], MOD - 2, MOD);
    for(int i = n; i > 0; i--)
        ifac[i - 1] = ifac[i] * i % MOD;
}
int C(int n, int k) {
    if(k < 0 || k > n) return 0;
    return fac[n] * ifac[k] % MOD * ifac[n - k] % MOD;
}
int P(int n, int k) {
    return k < 0 || k > n ? 0 : fac[n] * ifac[n - k] % MOD;
}
// n 種東西可重複取 k 個
int H(int n, int k) { return C(n + k - 1, k); }
int catalan(int n) {
    return (C(2 * n, n) - C(2 * n, n + 1) + MOD) % MOD;
}
// n! / (k1! k2! ...)
int multinom(int n, const vector<int> &k) {
    int res = fac[n];
    for(int x : k) res = res * ifac[x] % MOD;
    return res;
}
