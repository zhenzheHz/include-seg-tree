// 折半枚舉: n <= 40, 子集和恰為 x 的子集個數
// 2^40 太多, 拆成兩半各 2^20 個和, 一半排序後對另一半二分搜
// O(2^(n/2) n). 變形: 和 <= x 的最大值
// -> 對每個 v 在 R 找 <= x - v 的最大者
// 其他: 4 個陣列各選一個和為 0 (兩兩合併); 雙向 BFS (起終點各走一半)
int meet(const vector<int> &a, int x) {
    int n = a.size();
    // a[l..r-1] 的所有子集和, 排序後回傳
    auto gen = [&](int l, int r) {
        vector<int> s = {0};
        for(int i = l; i < r; i++) {
            int k = s.size();
            for(int j = 0; j < k; j++)
                s.push_back(s[j] + a[i]);
        }
        sort(s.begin(), s.end());
        return s;
    };
    vector<int> L = gen(0, n / 2), R = gen(n / 2, n);
    int res = 0;
    for(int v : L) {
        res += upper_bound(R.begin(), R.end(), x - v)
             - lower_bound(R.begin(), R.end(), x - v);
    }
    return res;
}
