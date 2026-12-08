// Fibonacci Nim: n 顆, 先手第一次拿 1..n-1,
// 之後每次最多拿上一手的 2 倍
// 拿到最後一顆的人贏. 先手必敗 <=> n 是 Fibonacci 數
// Euclid 遊戲: 兩數 a, b > 0, 每次把大的減去小的的
// 正整數倍 (不能變負)
// 先把某個數變成 0 的人贏. 回傳先手是否必勝
bool euclid(int a, int b) {
    if(a < b) swap(a, b);
    if(a % b == 0 || a / b >= 2) return true;
    return !euclid(b, a - b);
}
// 切割型 (Kayles): 一排 n 個, 每次拿走連續 1 或 2 個, 剩下斷成兩段
// sg[n] = mex{ sg[l] ^ sg[r] : l + r = n - t }, O(n^2)
// 多排同時玩: 各排 sg 做 xor. 拿法不同時只改 t 的範圍
int kay[MAXN];
void calc_kayles(int n) {
    for(int i = 0; i <= n; i++) {
        set<int> s;
        for(int t = 1; t <= 2 && t <= i; t++)
            for(int l = 0; l + t <= i; l++)
                s.insert(kay[l] ^ kay[i - t - l]);
        kay[i] = 0;
        while(s.count(kay[i])) kay[i]++;
    }
}
// 樹上 Green Hackenbush: 根接地, 每次砍一條邊, 跟根斷開的部分消失
// sg(v) = xor over 小孩 (sg(c) + 1); 先手勝 <=> sg(根) != 0
vector<int> g[MAXN];
int hack(int cur, int from) {
    int r = 0;
    for(int nxt : g[cur])
        if(nxt != from) r ^= hack(nxt, cur) + 1;
    return r;
}
// 得分型: 兩人輪流從陣列左端或右端拿一個數, 都想讓自己總和最大
// d[l][r] = 在 a[l..r] 上 先手得分 - 後手得分
// 先手得分 = (sum + d) / 2
int score_game(const vector<int> &a) { // 回傳先手得分, O(n^2)
    int n = a.size(), sum = 0;
    vector<vector<int>> d(n, vector<int>(n));
    for(int i = 0; i < n; i++) d[i][i] = a[i], sum += a[i];
    for(int len = 2; len <= n; len++)
        for(int l = 0, r = len - 1; r < n; l++, r++)
            d[l][r] = max(a[l] - d[l + 1][r],
                          a[r] - d[l][r - 1]);
    return n ? (sum + d[0][n - 1]) / 2 : 0;
}
// 圖上有環的遊戲 (可能平手): 棋子在點上, 輪流沿有向邊走, 不能走的輸
// 從終態反向 BFS. res: 1 必勝, -1 必敗, 0 平手 (會一直走下去)
// rg: 反圖; deg: 出度 (會被改掉)
vector<int> rg[MAXN];
int deg[MAXN], res[MAXN];
void retro(int n) {
    queue<int> q;
    for(int i = 1; i <= n; i++) {
        res[i] = 0;
        if(!deg[i]) res[i] = -1, q.push(i);
    }
    while(!q.empty()) {
        int cur = q.front(); q.pop();
        for(int pre : rg[cur]) if(!res[pre]) {
            if(res[cur] == -1) // 可走到必敗 -> 必勝
                res[pre] = 1, q.push(pre);
            else if(--deg[pre] == 0) // 全部走到必勝 -> 必敗
                res[pre] = -1, q.push(pre);
        }
    }
}
