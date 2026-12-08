// 數位 DP: 數 [0, x] 中符合條件的數, 答案 calc(r) - calc(l - 1)
// 例 (CSES Counting Numbers): 相鄰兩位數字不同
// pos: 第幾位, pre: 上一位 (10 = 還在前導零), tight: 前面都等於 x
// 只有 !tight 時記憶化 (tight 的狀態每個 pos 只會走到一次)
string s;
int memo[20][11];
int dfs(int pos, int pre, bool tight) {
    if(pos == (int)s.size()) return 1; // 走完: 這個數合法
    if(!tight && memo[pos][pre] != -1) return memo[pos][pre];
    int res = 0, lim = tight ? s[pos] - '0' : 9;
    for(int d = 0; d <= lim; d++) {
        if(d == pre) continue; // 條件寫在這裡
        int np = pre == 10 && d == 0 ? 10 : d;
        res += dfs(pos + 1, np, tight && d == lim);
    }
    if(!tight) memo[pos][pre] = res;
    return res;
}
int calc(int x) {
    if(x < 0) return 0;
    s = to_string(x), memset(memo, -1, sizeof memo);
    return dfs(0, 10, 1);
}
// 常見改法 (狀態加進 dfs 參數和 memo 維度):
// 數字和 % k == 0: 加 sum (mod k), 結尾 return sum == 0
// 含某數字 / 子字串: 加 flag 或 KMP 狀態
// 要所有合法數的總和: 回傳 pair{個數, 總和}
// 0 會被算成一個合法數 (全前導零), 不要的話自行扣掉
