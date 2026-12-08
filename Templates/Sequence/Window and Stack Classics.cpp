// 1. 雙指標: 最多含 k 種不同數字的最長子陣列, O(n)
// 套路: r 往右加, 不合法就移 l; 需要「條件對區間有單調性」
int longest_k_distinct(const vector<int> &a, int k) {
    map<int, int> cnt; // 值域小可改陣列
    int best = 0;
    for(int l = 0, r = 0; r < (int)a.size(); r++) {
        cnt[a[r]]++;
        while((int)cnt.size() > k) {
            if(--cnt[a[l]] == 0) cnt.erase(a[l]);
            l++;
        }
        best = max(best, r - l + 1);
    }
    return best;
}
// 2. 和恰為 k 的子陣列個數 (可有負數): 前綴和 + map, O(n log n)
// 變形: 和 % m == 0 -> 存 pre % m; 0 和 1 個數相等 -> 0 當 -1
int count_sum_k(const vector<int> &a, int k) {
    map<int, int> cnt;
    cnt[0] = 1;
    int pre = 0, res = 0;
    for(int x : a) {
        pre += x;
        if(cnt.count(pre - k)) res += cnt[pre - k];
        cnt[pre]++;
    }
    return res;
}
// 3. 滑動視窗最小值 (長度 k): deque 存 index, 值遞增, O(n)
// 回傳 res[i] = min(a[i..i+k-1]); 最大值把 >= 改成 <=
vector<int> window_min(const vector<int> &a, int k) {
    deque<int> dq;
    vector<int> res;
    for(int i = 0; i < (int)a.size(); i++) {
        while(!dq.empty() && a[dq.back()] >= a[i])
            dq.pop_back();
        dq.push_back(i);
        if(dq.front() <= i - k) dq.pop_front();
        if(i >= k - 1) res.push_back(a[dq.front()]);
    }
    return res;
}
// 4. 直方圖最大矩形: 單調堆疊, 每個高度往左右延伸到第一個更矮的
// 0/1 矩陣最大全 1 矩形: 逐列把每行連續 1 的高度丟進來
int max_rect(const vector<int> &h) {
    int n = h.size(), best = 0;
    vector<int> stk; // 高度遞增的 index
    for(int i = 0; i <= n; i++) {
        int cur = i < n ? h[i] : 0;
        while(!stk.empty() && h[stk.back()] >= cur) {
            int ht = h[stk.back()]; stk.pop_back();
            int left = stk.empty() ? -1 : stk.back();
            best = max(best, ht * (i - left - 1));
        }
        stk.push_back(i);
    }
    return best;
}
// 5. 所有子陣列最小值的總和: 算 a[i] 是幾個子陣列的最小值
// 左邊找 < a[i], 右邊找 <= a[i] (避免相同值重複算). 可能要 mod
int sum_sub_min(const vector<int> &a) {
    int n = a.size(), res = 0;
    vector<int> L(n), R(n), stk;
    for(int i = 0; i < n; i++) {
        while(!stk.empty() && a[stk.back()] >= a[i])
            stk.pop_back();
        L[i] = stk.empty() ? -1 : stk.back();
        stk.push_back(i);
    }
    stk.clear();
    for(int i = n - 1; i >= 0; i--) {
        while(!stk.empty() && a[stk.back()] > a[i])
            stk.pop_back();
        R[i] = stk.empty() ? n : stk.back();
        stk.push_back(i);
    }
    for(int i = 0; i < n; i++)
        res += a[i] * (i - L[i]) * (R[i] - i);
    return res;
}
