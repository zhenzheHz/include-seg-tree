// a[0]^a[1]^...^a[k-1] mod m (a[i] >= 0, 0^0 = 1)
// 需要 mpow (mpow(0, 0) 要回傳 1 % m), euler_phi
// 擴展歐拉: b >= phi(m) 時 x^b = x^(b mod phi + phi) (mod m)
// min(a[i]^a[i+1]^... 的真實值, cap)
int cap_pow(const vector<int> &a, int i, int cap) {
    if(i + 1 == (int)a.size() || a[i] == 1)
        return min(a[i], cap);
    int e = cap_pow(a, i + 1, 64), r = 1;
    if(a[i] == 0) return min<int>(e == 0, cap);
    while(e-- && r < cap)
        r = min((__int128)r * a[i], (__int128)cap);
    return r;
}
// 呼叫 tower(a, 0, m)
int tower(const vector<int> &a, int i, int m) {
    if(m == 1) return 0;
    if(i + 1 == (int)a.size()) return a[i] % m;
    int p = euler_phi(m), e = tower(a, i + 1, p);
    if(cap_pow(a, i + 1, p) >= p) e += p;
    return mpow(a[i], e, m);
}
