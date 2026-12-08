// 回傳一組 LIS 的 index, O(n log n)
// 嚴格遞增: lower_bound; 非遞減: upper_bound; 遞減: 取負
vector<int> lis(const vector<int> &a) {
    int n = a.size();
    // g[k]: 長度 k + 1 的最小結尾, gi[k]: 它的 index
    vector<int> g, gi, pre(n, -1), res;
    for(int i = 0; i < n; i++) {
        int k = lower_bound(g.begin(), g.end(), a[i])
                - g.begin();
        if(k == (int)g.size())
            g.push_back(a[i]), gi.push_back(i);
        else g[k] = a[i], gi[k] = i;
        pre[i] = k ? gi[k - 1] : -1;
    }
    if(gi.empty()) return res;
    for(int i = gi.back(); i != -1; i = pre[i])
        res.push_back(i);
    reverse(res.begin(), res.end());
    return res;
}
// 2. LIS 個數 (嚴格遞增), 回傳 {長度, 個數 mod MOD}, O(n log n)
// a 先離散化成 1..m. BIT 存 {長度, 方法數}, 合併: 取長的, 一樣長相加
pair<int, int> mrg(pair<int, int> a, pair<int, int> b) {
    if(a.first != b.first) return max(a, b);
    return {a.first, (a.second + b.second) % MOD};
}
pair<int, int> lis_count(const vector<int> &a, int m) {
    vector<pair<int, int>> t(m + 1, {0, 0});
    pair<int, int> res = {0, 0};
    for(int x : a) {
        pair<int, int> b = {0, 1}; // 空的前綴: 長度 0, 1 種
        for(int i = x - 1; i > 0; i -= i & -i)
            b = mrg(b, t[i]);
        b.first++;
        for(int i = x; i <= m; i += i & -i)
            t[i] = mrg(t[i], b);
        res = mrg(res, b);
    }
    return res;
}
// 3. 二維 LIS (套信封): {w, h} 都要嚴格遞增才能套進去, 最多套幾層
// 依 w 遞增排序, w 相同時 h 遞減 (同 w 最多選一個),
// 再對 h 做嚴格 LIS
int envelopes(vector<pair<int, int>> v) {
    sort(v.begin(), v.end(), [](auto x, auto y) {
        return x.first != y.first ? x.first < y.first
                                  : x.second > y.second;
    });
    vector<int> g;
    for(auto [w, h] : v) {
        auto it = lower_bound(g.begin(), g.end(), h);
        if(it == g.end()) g.push_back(h);
        else *it = h;
    }
    return g.size();
}
// 4. Dilworth: 最少幾個「不上升」子序列蓋住序列 = 嚴格 LIS
// 最少幾個「嚴格遞增」子序列 = 最長不上升子序列 (取負, upper_bound)
// 例: 攔截飛彈 / 最少幾條遞減的隊伍
