// 樹 1-based, 根 1, g 為鄰接表. 遞迴深度 = 樹高 (鏈狀 2e5 通常可以)
vector<int> g[MAXN];
int n, w[MAXN];
// 1. 最大權獨立集 (相鄰的點不能同時選): dp[v][0/1] = v 不選/選
int dp[MAXN][2];
void mis(int cur, int from) {
    dp[cur][0] = 0, dp[cur][1] = w[cur];
    for(int nxt : g[cur]) if(nxt != from) {
        mis(nxt, cur);
        dp[cur][0] += max(dp[nxt][0], dp[nxt][1]);
        dp[cur][1] += dp[nxt][0];
    }
} // 答案 max(dp[1][0], dp[1][1]); 最小點覆蓋 = 總權 - 最大獨立集
// 2. 樹上背包 (選課): 選 v 之前必須先選它的父親, 恰選 m 個, 最大權
// f[v][j] = v 子樹中選 j 個 (含 v) 的最大權. 合併時只跑到目前 size,
// 總複雜度 O(n^2) (每對點只在 LCA 合併一次)
// 森林: 開虛擬根 0 (w = 0) 連到所有根, 答案 f[0][m + 1]
vector<int> f[MAXN];
int sz[MAXN];
void tree_knap(int cur, int from) {
    f[cur] = {-INF, w[cur]}, sz[cur] = 1;
    for(int nxt : g[cur]) if(nxt != from) {
        tree_knap(nxt, cur);
        vector<int> nf(sz[cur] + sz[nxt] + 1, -INF);
        for(int i = 1; i <= sz[cur]; i++) if(f[cur][i] > -INF)
            for(int j = 0; j <= sz[nxt]; j++) {
                int add = j ? f[nxt][j] : 0;
                if(add == -INF) continue;
                nf[i + j] = max(nf[i + j], f[cur][i] + add);
            }
        f[cur] = nf, sz[cur] += sz[nxt];
    }
}
// 3. 換根 DP: 每個點到其他所有點的距離和, O(n)
// 先以 1 為根算 down[v] = v 到子樹內所有點距離和,
// 再往下推: ans[c] = ans[v] - sz[c] + (n - sz[c])
// 套路: 根從 v 移到 c 時, c 子樹的點都近 1, 其他點都遠 1
int down[MAXN], ans[MAXN];
void dfs1(int cur, int from) {
    sz[cur] = 1, down[cur] = 0;
    for(int nxt : g[cur]) if(nxt != from) {
        dfs1(nxt, cur);
        sz[cur] += sz[nxt], down[cur] += down[nxt] + sz[nxt];
    }
}
void dfs2(int cur, int from) {
    for(int nxt : g[cur]) if(nxt != from) {
        ans[nxt] = ans[cur] - sz[nxt] + (n - sz[nxt]);
        dfs2(nxt, cur);
    }
} // dfs1(1, 0), ans[1] = down[1], dfs2(1, 0)
// 4. Euler tour: 子樹 v = 區間 [tin[v], tout[v]] -> BIT
// 單點改 v: add(tin[v]); 子樹和: qry(tin[v], tout[v])
int tin[MAXN], tout[MAXN], timer;
void euler_tour(int cur, int from) {
    tin[cur] = ++timer;
    for(int nxt : g[cur])
        if(nxt != from) euler_tour(nxt, cur);
    tout[cur] = timer;
}
// 5. 啟發式合併 (small to large): 每個子樹有幾種不同顏色 c[v]
// 小的 set 倒進大的: 每個元素被搬時所在 set 至少變 2 倍, 最多搬
// log n 次 -> O(n log^2 n). swap 兩個 set 是 O(1)
// 變形: 子樹中出現最多次的顏色 -> 改用 map<顏色, 次數>
int c[MAXN], distinct_cnt[MAXN];
set<int> st[MAXN];
void small_large(int cur, int from) {
    st[cur] = {c[cur]};
    for(int nxt : g[cur]) if(nxt != from) {
        small_large(nxt, cur);
        if(st[nxt].size() > st[cur].size())
            swap(st[cur], st[nxt]);
        for(int x : st[nxt]) st[cur].insert(x);
        st[nxt].clear();
    }
    distinct_cnt[cur] = st[cur].size();
}
// 6. 最大匹配 (選最多條不共點的邊), 貪心: 由下往上, 自己和
// 某個小孩都還沒配就配在一起. 樹是二分圖: 最小點覆蓋 = 最大匹配
bool used[MAXN];
int match_cnt;
void tree_match(int cur, int from) {
    for(int nxt : g[cur]) if(nxt != from) {
        tree_match(nxt, cur);
        if(!used[cur] && !used[nxt])
            used[cur] = used[nxt] = 1, match_cnt++;
    }
}
// 7. 最小支配集 (每個點自己被選或有鄰居被選), 帶權 w 也可以
// ds[v][0]: v 被選; [1]: v 沒選但被某個小孩支配;
// [2]: v 沒選也還沒被支配 (要靠父親)
// 答案 min(ds[1][0], ds[1][1])
int ds[MAXN][3];
void dom_set(int cur, int from) {
    int s0 = 0, s1 = 0, s2 = 0;
    int extra = INF; // 強迫一個小孩被選的最小代價
    for(int nxt : g[cur]) if(nxt != from) {
        dom_set(nxt, cur);
        int *d = ds[nxt], best = min(d[0], d[1]);
        s0 += min(best, d[2]), s1 += best;
        s2 = min(INF, s2 + d[1]);
        extra = min(extra, d[0] - best);
    }
    ds[cur][0] = w[cur] + s0;
    ds[cur][1] = extra == INF ? INF : s1 + extra;
    ds[cur][2] = s2;
}
