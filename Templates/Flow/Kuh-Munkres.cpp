// KM (匈牙利) 最小權完美匹配 O(n^3), 1-based
// a[i][j] 為左 i 配右 j 的花費
// 最大權: 花費取負. 沒有的邊設 INF
// 回傳 {總花費, mr} (mr[j] = 右 j 配到的左點), 無解回傳 INF
using vi = vector<int>;
pair<int, vi> km(int n, const vector<vi> &a) {
    vector<int> u(n + 1), v(n + 1), p(n + 1), way(n + 1);
    for(int i = 1; i <= n; i++) {
        p[0] = i;
        int j0 = 0;
        vector<int> mn(n + 1, INF); vector<bool> used(n + 1);
        do {
            used[j0] = 1;
            int i0 = p[j0], d = INF, j1 = 0;
            for(int j = 1; j <= n; j++) if(!used[j]) {
                int cur = a[i0][j] >= INF ? INF
                        : a[i0][j] - u[i0] - v[j];
                if(cur < mn[j]) mn[j] = cur, way[j] = j0;
                if(mn[j] < d) d = mn[j], j1 = j;
            }
            if(d >= INF) return {INF, {}};
            for(int j = 0; j <= n; j++) {
                if(used[j]) u[p[j]] += d, v[j] -= d;
                else if(mn[j] < INF) mn[j] -= d;
            }
            j0 = j1;
        } while(p[j0]);
        do {
            int j1 = way[j0];
            p[j0] = p[j1], j0 = j1;
        } while(j0);
    }
    int res = 0;
    for(int j = 1; j <= n; j++) res += a[p[j]][j];
    return {res, p};
}
