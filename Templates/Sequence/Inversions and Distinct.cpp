// 需要 BIT. 值先離散化成 1..m
// 1. 逆序數 (i < j 且 a[i] > a[j] 的對數), O(n log n)
// = 只能交換相鄰兩個時, 排好序的最少交換次數
// 任意兩個都能交換: 最少次數 = n - (排列的環數)
int inversions(const vector<int> &a, int m) {
    BIT bit(m);
    int res = 0;
    for(int i = (int)a.size() - 1; i >= 0; i--)
        res += bit.qry(a[i] - 1), bit.add(a[i], 1);
    return res;
}
// 2. s 變成 t 最少幾次相鄰交換 (字元可重複, 不能變回傳 -1)
// s 中第 k 個 'x' 一定配 t 中第 k 個 'x' -> 得到每個字元的目標位置
// p, 答案 = p 的逆序數
int min_swaps(const string &s, const string &t) {
    int n = s.size();
    if((int)t.size() != n) return -1;
    vector<vector<int>> pos(256);
    vector<int> idx(256, 0), p(n);
    for(int i = 0; i < n; i++)
        pos[(unsigned char)t[i]].push_back(i + 1);
    for(int i = 0; i < n; i++) {
        unsigned char ch = s[i];
        if(idx[ch] == (int)pos[ch].size()) return -1;
        p[i] = pos[ch][idx[ch]++];
    }
    return inversions(p, n);
}
// 3. 離線: 每個詢問 [l, r] 中有幾種不同的數, O((n + q) log n)
// 詢問依 r 排序, 掃到 i 時每種數只在「最後一次出現」的位置記 1:
// 把 last[a[i]] 的 1 拿掉, 在 i 放 1. 答案 = [l, r] 的和
// 變形: 出現 >= 2 次的種類數 -> 改成在「倒數第二次出現」記 1
// 強制線上: 主席樹, 第 i 版存「last 在 i 之前」的點
vector<int> distinct_q(const vector<int> &a,
                       vector<array<int, 3>> qs) {
    int n = (int)a.size() - 1; // a[1..n], qs = {l, r, id}
    sort(qs.begin(), qs.end(), [](auto &x, auto &y) {
        return x[1] < y[1];
    });
    BIT bit(n);
    map<int, int> last;
    vector<int> res(qs.size());
    int i = 0;
    for(auto [l, r, id] : qs) {
        while(i < r) {
            i++;
            if(last.count(a[i])) bit.add(last[a[i]], -1);
            bit.add(i, 1), last[a[i]] = i;
        }
        res[id] = bit.qry(l, r);
    }
    return res;
}
