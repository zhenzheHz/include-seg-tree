// 離線動態 MST: 每條邊存在於時間 [l, r)
// 求 t = 0..d-1 的 MST 權重 (不連通為 -1), O(m log d log n)
// E 只留與 [0, d) 相交的邊並依 w 排序, solve(0, d - 1, E, 0)
struct Edge { int u, v, w, l, r; };
// init: pa[i] = i, sz[i] = 1, comps = n
int n, ans[MAXN], pa[MAXN], sz[MAXN], comps;
vector<pair<int, int>> hist;
int find(int x) { while(x != pa[x]) x = pa[x]; return x; }
bool unite(int a, int b) {
    a = find(a), b = find(b);
    if(a == b) return false;
    if(sz[a] < sz[b]) swap(a, b);
    hist.push_back({a, b});
    pa[b] = a, sz[a] += sz[b], comps--;
    return true;
}
void rollback(int s) {
    while((int)hist.size() > s) {
        auto [a, b] = hist.back(); hist.pop_back();
        pa[b] = b, sz[a] -= sz[b], comps++;
    }
}
void solve(int L, int R, const vector<Edge> &E, int base) {
    int s0 = hist.size();
    if(L == R) {
        for(auto &e : E) if(unite(e.u, e.v)) base += e.w;
        ans[L] = comps == 1 ? base : -1;
        return rollback(s0);
    }
    vector<Edge> all, part, good, keep, EL, ER;
    for(auto &e : E)
        (e.l <= L && e.r > R ? all : part).push_back(e);
    // part 視為權重 -INF 先加
    for(auto &e : part) unite(e.u, e.v);
    // good: 一定在 MST 中
    for(auto &e : all) if(unite(e.u, e.v)) good.push_back(e);
    rollback(s0);
    for(auto &e : good) unite(e.u, e.v), base += e.w;
    int s1 = hist.size();
    // 不在 keep 中的 all 邊永遠用不到
    for(auto &e : all) if(unite(e.u, e.v)) keep.push_back(e);
    rollback(s1);
    int M = (L + R) / 2;
    auto cmp = [](Edge x, Edge y) { return x.w < y.w; };
    vector<Edge> pl, pr;
    for(auto &e : part) {
        if(e.l <= M) pl.push_back(e);
        if(e.r > M + 1) pr.push_back(e);
    }
    auto K = keep.begin(), KE = keep.end();
    merge(K, KE, pl.begin(), pl.end(),
          back_inserter(EL), cmp);
    merge(K, KE, pr.begin(), pr.end(),
          back_inserter(ER), cmp);
    solve(L, M, EL, base), solve(M + 1, R, ER, base);
    rollback(s0);
}
