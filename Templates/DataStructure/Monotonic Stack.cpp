// 單調堆疊 (0-based), O(n): 堆疊裡的值由底到頂遞減
// nxt[i] = 右邊第一個 > a[i] 的位置 (無則 n)
// prv[i] = 左邊第一個 >= a[i] 的位置 (無則 -1)
// 改「小於」: 把 a[stk.back()] < a[i] 改成 >
// a[i] 當最大值的區間 = (prv[i], nxt[i]), 見 Window & Stack
void mono(const vector<int> &a, vector<int> &nxt,
          vector<int> &prv) {
    int n = a.size();
    vector<int> stk;
    nxt.assign(n, n), prv.assign(n, -1);
    for(int i = 0; i < n; i++) {
        while(!stk.empty() && a[stk.back()] < a[i])
            nxt[stk.back()] = i, stk.pop_back();
        if(!stk.empty()) prv[i] = stk.back();
        stk.push_back(i);
    }
}
