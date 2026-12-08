// t = "#a#b#...#", d[i] = t 中以 i 為中心的回文半徑 (含自己)
// 對應原字串回文長度 d[i] - 1, 起點 (i - d[i] + 1) / 2
vector<int> manacher(const string &s) {
    string t = "#";
    for(char c : s) t += c, t += '#';
    int n = t.size(); vector<int> d(n);
    for(int i = 0, l = 0, r = -1; i < n; i++) {
        int k = i > r ? 1 : min(d[l + r - i], r - i + 1);
        while(i - k >= 0 && i + k < n && t[i - k] == t[i + k])
            k++;
        d[i] = k--;
        if(i + k > r) l = i - k, r = i + k;
    }
    return d;
}
