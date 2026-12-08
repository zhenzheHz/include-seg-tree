// z[i] = LCP(s, s[i..]), z[0] = n
vector<int> z_func(const string &s) {
    int n = s.size(); vector<int> z(n);
    if(n) z[0] = n;
    for(int i = 1, l = 0, r = 0; i < n; i++) {
        if(i < r) z[i] = min(r - i, z[i - l]);
        while(i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if(i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}
// 字串比對: z_func(p + '#' + t)
// s 的所有 border 長度: n - i (其中 i + z[i] == n)
