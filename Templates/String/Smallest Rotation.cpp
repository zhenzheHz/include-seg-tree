// 字典序最小旋轉的起點 pos, 答案 = (s + s).substr(pos, n)
int min_rot(const string &s) {
    int n = s.size(), i = 0, j = 1;
    string t = s + s;
    while(i < n && j < n) {
        int k = 0;
        while(k < n && t[i + k] == t[j + k]) k++;
        if(t[i + k] <= t[j + k]) j += k + 1;
        else i += k + 1;
        if(i == j) j++;
    }
    return i < n ? i : j;
}
