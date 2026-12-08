// 背包總整理: 容量 W, 重量 w[i], 價值 v[i], 物品 0-based
// dp[j] = 用掉容量 <= j 的最大價值, 初值全 0, 答案 dp[W]
// 命題變化 (轉移不變, 只改初值 / 運算):
// - 剛好裝滿: 初值 dp[0] = 0, 其餘 -INF (-INF 不能拿來轉移)
// - 最少幾個湊出 j: max 改 min, v[i] 當 1,
//   初值 dp[0] = 0 其餘 INF
// - 湊出 j 的方法數: max 改 +, 初值 dp[0] = 1 (見 coin_ways)
// - 能不能湊出 j: bitset b |= b << w[i] (見 CSES money_sums)
// - W 很大 (1e9) 但價值總和小: dp[價值] = 最小重量 (AtCoder E)
// - n <= 40, W 很大: 折半枚舉 (Meet in the Middle)
// - 選 v 之前要先選父親 (依賴背包): 樹上背包 (Tree Classics)
// - 混合 (有的 0-1, 有的無限, 有的有限): 同一個 dp, 每個物品
//   照自己的類型做對應的那一層迴圈
// 1~4 回傳 {最大價值, 每種物品拿幾個} (可回溯)
using vi = vector<int>;
// 1. 0-1 背包 (每個最多一個): j 由大到小, 才不會同一個用兩次
// tk[i][j] = 處理第 i 個時容量 j 有沒有拿它, 從最後一個往回推
pair<int, vi> zero_one(int W, const vi &w, const vi &v) {
    int n = w.size();
    vi dp(W + 1, 0), cnt(n);
    vector<vector<bool>> tk(n, vector<bool>(W + 1));
    for(int i = 0; i < n; i++)
        for(int j = W; j >= w[i]; j--)
            if(dp[j - w[i]] + v[i] > dp[j])
                dp[j] = dp[j - w[i]] + v[i], tk[i][j] = 1;
    for(int i = n - 1, j = W; i >= 0; i--)
        if(tk[i][j]) cnt[i] = 1, j -= w[i];
    return {dp[W], cnt};
}
// 2. 無限背包 (每種無限個): j 由小到大, O(nW)
// from[j] = 容量 j 最後放的物品, -1 = 空著一格
pair<int, vi> unbounded(int W, const vi &w, const vi &v) {
    int n = w.size();
    vector<int> dp(W + 1), from(W + 1, -1), cnt(n);
    for(int j = 1; j <= W; j++) {
        dp[j] = dp[j - 1];
        for(int i = 0; i < n; i++)
            if(w[i] <= j && dp[j - w[i]] + v[i] > dp[j])
                dp[j] = dp[j - w[i]] + v[i], from[j] = i;
    }
    for(int j = W; j > 0;)
        if(from[j] < 0) j--;
        else cnt[from[j]]++, j -= w[from[j]];
    return {dp[W], cnt};
}
// 3. 有限背包 (第 i 種最多 c[i] 個), 二進位拆分 O(W sum log c)
// 數量拆成 1, 2, 4, ..., 剩餘, 每包當一個 0-1 物品; tk 記錄有沒有拿
pair<int, vi> bounded(int W, const vi &w, const vi &v,
                      const vi &c) {
    vector<pair<int, int>> pk; // {物品, 這包幾個}
    for(int i = 0; i < (int)w.size(); i++)
        for(int k = 1, left = c[i]; left > 0; k *= 2)
            pk.push_back({i, min(k, left)}), left -= k;
    vector<int> dp(W + 1), cnt(w.size());
    vector<vector<bool>> tk(pk.size(), vector<bool>(W + 1));
    for(int p = 0; p < (int)pk.size(); p++) {
        auto [i, k] = pk[p];
        for(int j = W; j >= k * w[i]; j--)
            if(dp[j - k * w[i]] + k * v[i] > dp[j]) {
                dp[j] = dp[j - k * w[i]] + k * v[i];
                tk[p][j] = 1;
            }
    }
    for(int p = (int)pk.size() - 1, j = W; p >= 0; p--)
        if(tk[p][j]) cnt[pk[p].first] += pk[p].second,
                     j -= pk[p].second * w[pk[p].first];
    return {dp[W], cnt};
}
// 4. 有限背包, 單調隊列優化 O(nW)
// 同餘 r 的容量 j = r + s w:
// dp[j] = s v + max(pv[r + k w] - k v), k in [s - c, s]
// k 的範圍是滑動視窗 -> 單調隊列存 k, val(k) 遞減
// tk[i][j] = 第 i 種拿幾個, 記憶體 O(nW); 不用回溯就拿掉 tk
pair<int, vi> bounded_mq(int W, const vi &w, const vi &v,
                         const vi &c) {
    int n = w.size();
    vector<int> dp(W + 1), pv, cnt(n), q(W + 1);
    vector<vector<int>> tk(n, vector<int>(W + 1));
    for(int i = 0; i < n; i++) {
        pv = dp;
        for(int r = 0; r < w[i] && r <= W; r++) {
            int h = 0, t = 0; // q[h..t-1]
            auto val = [&](int s) {
                return pv[r + s * w[i]] - s * v[i];
            };
            for(int s = 0; r + s * w[i] <= W; s++) {
                while(h < t && val(q[t - 1]) <= val(s)) t--;
                q[t++] = s;
                if(q[h] < s - c[i]) h++;
                int j = r + s * w[i];
                dp[j] = val(q[h]) + s * v[i];
                tk[i][j] = s - q[h];
            }
        }
    }
    for(int i = n - 1, j = W; i >= 0; i--)
        cnt[i] = tk[i][j], j -= tk[i][j] * w[i];
    return {dp[W], cnt};
}
// 5. 分組背包: 每組最多選一個. 組在最外層, j 由大到小,
// 組內的物品放最內層 (先固定 j 再試每個物品, 才不會選到兩個)
// grp[g] = {{w, v}, ...}
int group_knap(int W,
               const vector<vector<pair<int, int>>> &grp) {
    vi dp(W + 1, 0);
    for(auto &g : grp)
        for(int j = W; j >= 0; j--)
            for(auto [wi, val] : g)
                if(j >= wi)
                    dp[j] = max(dp[j], dp[j - wi] + val);
    return dp[W];
}
// 6. 二維費用: 每個物品有重量 w 和體積 u, 兩個上限 W, U, 0-1
// dp[j][k] 兩維都由大到小, O(n W U)
int knap_2d(int W, int U, const vi &w, const vi &u,
            const vi &v) {
    vector<vi> dp(W + 1, vi(U + 1, 0));
    for(int i = 0; i < (int)w.size(); i++)
        for(int j = W; j >= w[i]; j--)
            for(int k = U; k >= u[i]; k--)
                dp[j][k] = max(dp[j][k],
                               dp[j - w[i]][k - u[i]] + v[i]);
    return dp[W][U];
}
// 7. 剛好裝滿的最大價值 (0-1), 裝不滿回傳 -1
int exact_fill(int W, const vi &w, const vi &v) {
    vi dp(W + 1, -INF);
    dp[0] = 0;
    for(int i = 0; i < (int)w.size(); i++)
        for(int j = W; j >= w[i]; j--)
            if(dp[j - w[i]] > -INF)
                dp[j] = max(dp[j], dp[j - w[i]] + v[i]);
    return dp[W] > -INF ? dp[W] : -1;
}
// 8. 最少幾枚硬幣湊出 x (每種無限個), 湊不出回傳 -1
int min_coins(int x, const vi &c) {
    vi dp(x + 1, INF);
    dp[0] = 0;
    for(int j = 1; j <= x; j++)
        for(int ci : c)
            if(j >= ci && dp[j - ci] < INF)
                dp[j] = min(dp[j], dp[j - ci] + 1);
    return dp[x] < INF ? dp[x] : -1;
}
// 9. 0-1 選若干個使重量和恰為 j 的方法數 (mod MOD)
// 無限個: j 改由小到大; 有序 (排列數) 見 coin_ways
vi count_ways(int W, const vi &w) {
    vi dp(W + 1, 0);
    dp[0] = 1;
    for(int wi : w)
        for(int j = W; j >= wi; j--)
            dp[j] = (dp[j] + dp[j - wi]) % MOD;
    return dp;
}
