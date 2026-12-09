// 弦圖 (chordal): 每個長度 >= 4 的環都有弦; 區間圖、樹都是弦圖
// MCS: 每次拜訪「已拜訪鄰居最多」的點, 0-based, O(n + m)
// ord 反過來是完美消去序 (PEO), 弦圖上可貪心做:
//   最大團 = 色數 = max(拜訪時已拜訪鄰居數 + 1)
//   著色: 依 ord 順序, 每點塗鄰居沒用過的最小顏色
//   最大獨立集: 依 ord 反序, 能選就選
struct Chordal {
    int n;
    vector<vector<int>> g;
    vector<int> ord, rk, lab;
    Chordal(int n) : n(n), g(n) {}
    void add(int u, int v) { g[u].push_back(v), g[v].push_back(u); }
    int mcs() { // 回傳最大團 (假設是弦圖)
        vector<vector<int>> bk(n + 1);
        rk.assign(n, -1), lab.assign(n, 0), ord.clear();
        for(int i = 0; i < n; i++) bk[0].push_back(i);
        int best = 0, ans = 0;
        for(int i = 0; i < n; i++) {
            int v = -1;
            while(v == -1) {
                while(bk[best].empty()) best--;
                int x = bk[best].back();
                bk[best].pop_back();
                if(rk[x] == -1 && lab[x] == best) v = x;
            }
            rk[v] = i, ord.push_back(v);
            ans = max(ans, lab[v] + 1);
            for(int u : g[v]) if(rk[u] == -1) {
                bk[++lab[u]].push_back(u);
                best = max(best, lab[u]);
            }
        }
        return ans;
    }
    bool is_chordal() { // 需先 mcs(), O(m log m)
        for(auto &v : g) sort(v.begin(), v.end());
        for(int v = 0; v < n; v++) {
            int p = -1;
            for(int u : g[v]) // p: 比 v 早拜訪中最晚的
                if(rk[u] < rk[v] && (p == -1 || rk[u] > rk[p])) p = u;
            if(p == -1) continue;
            for(int u : g[v])
                if(rk[u] < rk[v] && u != p &&
                   !binary_search(g[p].begin(), g[p].end(), u))
                    return false;
        }
        return true;
    }
};
