// pi[i]: s[0..i] 最長相等真前後綴長度
vector<int> prefix(const string &s) {
    vector<int> pi(s.size());
    for(int i = 1, j = 0; i < (int)s.size(); i++) {
        while(j && s[i] != s[j]) j = pi[j - 1];
        if(s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}
// p 在 t 中所有出現的起點
vector<int> match(const string &t, const string &p) {
    vector<int> pi = prefix(p), res;
    for(int i = 0, j = 0; i < (int)t.size(); i++) {
        while(j && t[i] != p[j]) j = pi[j - 1];
        if(t[i] == p[j]) j++;
        if(j == (int)p.size())
            res.push_back(i - j + 1), j = pi[j - 1];
    }
    return res;
}
