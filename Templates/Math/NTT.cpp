// NTT 多項式乘法 mod 998244353, O(n log n), 需要 mpow
static constexpr int MOD = 998244353, G = 3;
void ntt(vector<int> &a, bool inv) {
    int n = a.size();
    for(int i = 1, j = 0; i < n; i++) {
        for(int k = n >> 1; (j ^= k) < k; k >>= 1);
        if(i < j) swap(a[i], a[j]);
    }
    for(int len = 2; len <= n; len <<= 1) {
        int w = mpow(G, (MOD - 1) / len, MOD);
        if(inv) w = mpow(w, MOD - 2, MOD);
        for(int i = 0; i < n; i += len)
            for(int j = 0, x = 1; j < len / 2; j++) {
                int u = a[i + j];
                int v = a[i + j + len / 2] * x % MOD;
                a[i + j] = (u + v) % MOD;
                a[i + j + len / 2] = (u - v + MOD) % MOD;
                x = x * w % MOD;
            }
    }
    if(!inv) return;
    int ni = mpow(n, MOD - 2, MOD);
    for(auto &x : a) x = x * ni % MOD;
}
vector<int> mul(vector<int> a, vector<int> b) {
    int need = a.size() + b.size() - 1, n = 1;
    while(n < need) n <<= 1;
    a.resize(n), b.resize(n), ntt(a, 0), ntt(b, 0);
    for(int i = 0; i < n; i++) a[i] = a[i] * b[i] % MOD;
    ntt(a, 1), a.resize(need);
    return a;
}
// 非負十進位大數乘法
string big_mul(const string &s, const string &t) {
    vector<int> a(s.rbegin(), s.rend());
    vector<int> b(t.rbegin(), t.rend());
    for(auto &x : a) x -= '0';
    for(auto &x : b) x -= '0';
    string res; int carry = 0;
    for(int x : mul(a, b)) {
        carry += x;
        res += char('0' + carry % 10), carry /= 10;
    }
    for(; carry; carry /= 10) res += char('0' + carry % 10);
    while(res.size() > 1 && res.back() == '0') res.pop_back();
    return string(res.rbegin(), res.rend());
}
