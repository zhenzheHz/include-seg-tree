// 差分約束: x_v - x_u <= w 建邊 u -> v 權 w
// 超級源點 0 連到 1..n 權 0. 邊寫成 (u, v, w):
// x_i - x_j >= c -> (i, j, -c)
// x_i - x_j == c -> (j, i, c) + (i, j, -c)
// x_i - x_j < c 改成 <= c - 1
// spfa(0, n) 回傳 false = 有負環 = 無解
// 否則 dis[i] 為一組解 (皆 <= 0, 可整體平移)
vector<pair<int, int>> g[MAXN];
int dis[MAXN], cnt[MAXN]; bool inq[MAXN];
bool spfa(int s, int n) { // 點 0..n
    fill(dis, dis + n + 1, INF);
    fill(cnt, cnt + n + 1, 0), fill(inq, inq + n + 1, 0);
    queue<int> q; q.push(s), dis[s] = 0, inq[s] = 1;
    while(!q.empty()) {
        int cur = q.front(); q.pop(); inq[cur] = 0;
        for(auto [nxt, w] : g[cur]) {
            if(dis[cur] + w >= dis[nxt]) continue;
            dis[nxt] = dis[cur] + w, cnt[nxt] = cnt[cur] + 1;
            if(cnt[nxt] > n) return false;
            if(!inq[nxt]) q.push(nxt), inq[nxt] = 1;
        }
    }
    return true;
}
