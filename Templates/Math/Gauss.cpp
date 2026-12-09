struct Frac { // 分數, 分母恆正 (中間用 __int128)
    int p, q;
    Frac(__int128 a = 0, __int128 b = 1) {
        if(b < 0) a = -a, b = -b;
        __int128 x = a < 0 ? -a : a, y = b;
        while(y) x %= y, swap(x, y);
        p = a / x, q = b / x;
    }
    using L = __int128;
    Frac operator+(Frac o) const {
        return Frac((L)p * o.q + (L)o.p * q, (L)q * o.q);
    }
    Frac operator-(Frac o) const {
        return Frac((L)p * o.q - (L)o.p * q, (L)q * o.q);
    }
    Frac operator*(Frac o) const {
        return Frac((L)p * o.p, (L)q * o.q);
    }
    Frac operator/(Frac o) const {
        return Frac((L)p * o.q, (L)q * o.p);
    }
    bool operator==(Frac o) const {
        return p == o.p && q == o.q;
    }
};
// Gauss-Jordan: a 為 n 列, 消去前 m 行 (其餘行一起做列運算)
// 回傳 rank, det 為前 m 行方陣的行列式
// 解 Ax = b: a = [A | b], m = 未知數個數
//   若有列前 m 個全 0 但 a[i][m] != 0 則無解; rank < m 則無限多解
//   否則 x[c] = a[i][m], c 為第 i 列的主元行
// 反矩陣: a = [A | I], m = n, rank == n 時右半即為 A^-1
// 用 double 時把 == T(0) 改成 fabs(x) < eps, 並選絕對值最大的主元
template<class T>
// mod p 版本: using T = Mint; (det 取模, 矩陣樹定理 / LGV 用)
struct Mint {
    static constexpr int P = 998244353; // 需為質數
    int v;
    Mint(int x = 0) : v((x % P + P) % P) {}
    Mint operator+(Mint o) const { return Mint(v + o.v); }
    Mint operator-(Mint o) const { return Mint(v - o.v); }
    Mint operator*(Mint o) const { return Mint((__int128)v * o.v % P); }
    Mint operator/(Mint o) const { return *this * Mint(mpow(o.v, P - 2, P)); }
    bool operator==(Mint o) const { return v == o.v; }
};
int gauss(vector<vector<T>> &a, int m, T &det) {
    int n = a.size(), r = 0; det = T(1);
    for(int c = 0; c < m && r < n; c++) {
        int p = r;
        while(p < n && a[p][c] == T(0)) p++;
        if(p == n) { det = T(0); continue; }
        if(p != r) swap(a[p], a[r]), det = det * T(-1);
        det = det * a[r][c];
        T iv = T(1) / a[r][c];
        for(auto &x : a[r]) x = x * iv;
        for(int i = 0; i < n; i++) {
            if(i == r || a[i][c] == T(0)) continue;
            T f = a[i][c];
            for(int j = c; j < (int)a[i].size(); j++)
                a[i][j] = a[i][j] - f * a[r][j];
        }
        r++;
    }
    if(r < m) det = T(0);
    return r;
}
