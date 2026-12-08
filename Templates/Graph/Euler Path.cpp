// 歐拉路徑 (Hierholzer), 1-based 點, 邊 id 0..m-1, O(m log m)
// 有解條件 (有邊的點要連通):
// 無向: 奇度點 0 個 (迴路) 或 2 個 (從較小的奇點出發)
// 有向: 全部 in == out, 或恰一點 out-in=1 (起點), 一點 in-out=1
// 每個 g[i] 排序後 euler(start()) 得字典序最小的點序列
int n, m, in[MAXN], out[MAXN];
bool directed, used[MAXN];
vector<pair<int, int>> g[MAXN]; // {nxt, id}
void add_edge(int u, int v, int id) {
    g[u].push_back({v, id}), out[u]++, in[v]++;
    if(!directed) g[v].push_back({u, id}), out[v]++, in[u]++;
}
int start() { // 度數不合回傳 0 (m = 0 也回傳 0, 自行處理)
    int s = 0, c1 = 0, c2 = 0;
    for(int i = n; i >= 1; i--) if(out[i]) s = i;
    for(int i = n; i >= 1; i--) {
        int d = directed ? out[i] - in[i] : out[i] % 2;
        if(d == 1) c1++, s = i;
        else if(d == -1) c2++;
        else if(d != 0) return 0;
    }
    if(directed && (c1 > 1 || c1 != c2)) return 0;
    if(!directed && c1 != 0 && c1 != 2) return 0;
    return s;
}
vector<int> euler(int s) { // 點序列; 長度 != m + 1 表示不連通
    vector<int> path, stk{s}, ptr(n + 1, 0);
    fill(used, used + m, 0);
    while(!stk.empty()) {
        int cur = stk.back();
        auto &e = g[cur];
        while(ptr[cur] < (int)e.size()
              && used[e[ptr[cur]].second]) ptr[cur]++;
        if(ptr[cur] == (int)e.size())
            path.push_back(cur), stk.pop_back();
        else {
            auto [nxt, id] = e[ptr[cur]++];
            used[id] = 1, stk.push_back(nxt);
        }
    }
    reverse(path.begin(), path.end());
    return path;
}
