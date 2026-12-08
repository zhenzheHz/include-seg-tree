// 全點對最短路, O(n^3), 1-based, n 約 500 以內
// 初始化: d[i][i] = 0, 有邊 d[u][v] = min(d[u][v], w), 其他 INF
// 負環: 跑完後某個 d[i][i] < 0
// nx[i][j]: i 到 j 的最短路上, i 的下一個點 (還原路徑用)
const int N = 505;
int n, d[N][N], nx[N][N];
void floyd() {
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++) nx[i][j] = j;
    for(int k = 1; k <= n; k++)
        for(int i = 1; i <= n; i++) if(d[i][k] < INF)
            for(int j = 1; j <= n; j++) if(d[k][j] < INF)
                if(d[i][k] + d[k][j] < d[i][j]) {
                    d[i][j] = d[i][k] + d[k][j];
                    nx[i][j] = nx[i][k];
                }
}
// 需 d[u][v] < INF 且無負環
vector<int> get_path(int u, int v) {
    vector<int> p{u};
    while(u != v) p.push_back(u = nx[u][v]);
    return p;
}
