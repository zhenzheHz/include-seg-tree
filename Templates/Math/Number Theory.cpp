int mpow(int a, int b, int m) {
    int r = 1 % m;
    for(a %= m; b; b >>= 1, a = (__int128)a * a % m)
        if(b & 1) r = (__int128)r * a % m;
    return r;
}
int exgcd(int a, int b, int &x, int &y) { // ax + by = gcd
    if(!b) return x = 1, y = 0, a;
    int g = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}
int inv(int a, int m) { // 不存在回傳 -1
    int x, y;
    return exgcd(a, m, x, y) == 1 ? (x % m + m) % m : -1;
}
// x = r1 (mod m1), x = r2 (mod m2) -> {x, lcm}, 無解 {-1, -1}
pair<int, int> crt(int r1, int m1, int r2, int m2) {
    int x, y, g = exgcd(m1, m2, x, y);
    if((r2 - r1) % g) return {-1, -1};
    int l = m1 / g * m2;
    int k = (__int128)((r2 - r1) / g) * x % (m2 / g);
    return {(((__int128)k * m1 + r1) % l + l) % l, l};
}
// 線性篩: lp[i] 最小質因數, phi[i], mu[i] (Mobius), 質數表 pr
int lp[MAXN], phi[MAXN], mu[MAXN]; vector<int> pr;
void sieve(int n) {
    phi[1] = mu[1] = 1;
    for(int i = 2; i <= n; i++) {
        if(!lp[i]) lp[i] = i, phi[i] = i - 1, mu[i] = -1, pr.push_back(i);
        for(int p : pr) {
            if(p > lp[i] || i * p > n) break;
            lp[i * p] = p;
            phi[i * p] = phi[i] * (i % p ? p - 1 : p);
            mu[i * p] = i % p ? -mu[i] : 0;
        }
    }
}
// O(sqrt n), 回傳 {質數, 次方}
vector<pair<int, int>> factorize(int n) {
    vector<pair<int, int>> res;
    for(int i = 2; i * i <= n; i++) if(n % i == 0) {
        int c = 0;
        while(n % i == 0) n /= i, c++;
        res.push_back({i, c});
    }
    if(n > 1) res.push_back({n, 1});
    return res;
}
int euler_phi(int n) { // O(sqrt n)
    int res = n;
    for(int i = 2; i * i <= n; i++) if(n % i == 0) {
        while(n % i == 0) n /= i;
        res -= res / i;
    }
    return n > 1 ? res - res / n : res;
}
bool is_prime(int n) { // Miller-Rabin, 對 64-bit 皆正確
    if(n < 2) return false;
    for(int p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37})
        if(n % p == 0) return n == p;
    int d = n - 1, s = 0;
    while(d % 2 == 0) d /= 2, s++;
    for(int a : {2, 325, 9375, 28178, 450775, 9780504,
                 1795265022}) {
        int x = mpow(a, d, n), r = 0;
        if(x == 0 || x == 1 || x == n - 1) continue;
        for(r = 1; r < s && x != n - 1; r++)
            x = (__int128)x * x % n;
        if(x != n - 1) return false;
    }
    return true;
}
