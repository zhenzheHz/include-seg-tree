// 1. 運算式求值: + - * / 括號、負號, 遞迴下降 (先移除空白)
// expr = term {+- term}, term = factor {*/ factor},
// factor = 數字 | (expr) | -factor. 除法為 C++ 的向 0 取整
// 加次方 ^ (右結合): factor 和 term 之間加一層 pw = factor [^ pw]
// 呼叫: ex = s, pos = 0, expr()
string ex;
int pos;
int expr();
int factor() {
    if(ex[pos] == '-') return pos++, -factor();
    if(ex[pos] == '(') {
        pos++;
        int v = expr();
        pos++; // ')'
        return v;
    }
    int v = 0;
    while(pos < (int)ex.size() && isdigit(ex[pos]))
        v = v * 10 + ex[pos++] - '0';
    return v;
}
int term() {
    int v = factor();
    while(pos < (int)ex.size() && (ex[pos] == '*' || ex[pos] == '/')) {
        char op = ex[pos++];
        int r = factor();
        v = op == '*' ? v * r : v / r;
    }
    return v;
}
int expr() {
    int v = term();
    while(pos < (int)ex.size() && (ex[pos] == '+' || ex[pos] == '-')) {
        char op = ex[pos++];
        int r = term();
        v = op == '+' ? v + r : v - r;
    }
    return v;
}
// 2. N 皇后方法數, bitmask 回溯 (n = 14 約 0.1 秒)
// 1 0 0 2 10 4 40 92 352 724 2680 14200 73712 365596 (n = 1..14)
int queens(int n, int col = 0, int d1 = 0, int d2 = 0, int row = 0) {
    if(row == n) return 1;
    int cnt = 0, ok = ((1 << n) - 1) & ~(col | d1 | d2);
    while(ok) {
        int b = ok & -ok;
        ok ^= b;
        cnt += queens(n, col | b, (d1 | b) << 1, (d2 | b) >> 1, row + 1);
    }
    return cnt;
}
// 3. 分頁置換 (作業系統): 記憶體放 k 頁, 依序存取 a, 回傳 page fault 數
// type 0 FIFO: 踢最早進來的; 1 LRU: 踢最久沒用的;
// 2 OPT (Belady): 踢下次使用最晚的 (最佳解), O(n log n)
int page_fault(const vector<int> &a, int k, int type) {
    int n = a.size(), f = 0;
    vector<int> nxt(n);
    map<int, int> last, key; // key[頁] = 排序鍵, 最小的先被踢
    for(int i = n - 1; i >= 0; i--) {
        nxt[i] = last.count(a[i]) ? last[a[i]] : n; // n = 之後不再用
        last[a[i]] = i;
    }
    set<pair<int, int>> st;
    for(int i = 0; i < n; i++) {
        int x = a[i], nk = type == 2 ? -nxt[i] : i;
        if(key.count(x)) {
            if(type) st.erase({key[x], x}), st.insert({key[x] = nk, x});
            continue;
        }
        f++;
        if((int)key.size() == k)
            key.erase(st.begin()->second), st.erase(st.begin());
        st.insert({key[x] = nk, x});
    }
    return f;
}
// 4. 萬用字元比對: '?' 配任一字元, '*' 配任意字串 (可空), O(nm)
bool wildcard(const string &s, const string &p) {
    int n = s.size(), m = p.size();
    vector<vector<char>> dp(n + 1, vector<char>(m + 1));
    dp[0][0] = 1;
    for(int j = 1; j <= m; j++) dp[0][j] = dp[0][j - 1] && p[j - 1] == '*';
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++)
            dp[i][j] = p[j - 1] == '*'
                           ? dp[i][j - 1] || dp[i - 1][j]
                           : dp[i - 1][j - 1] &&
                                 (p[j - 1] == '?' || p[j - 1] == s[i - 1]);
    return dp[n][m];
}
// 5. 兩台機器流水線 (Johnson): 每個工作先在 A 做 a 再到 B 做 b,
// 最小化全部完成時間. a < b 的依 a 遞增放前面, 其餘依 b 遞減放後面
int johnson(const vector<pair<int, int>> &job) {
    vector<pair<int, int>> f, s;
    for(auto p : job) (p.first < p.second ? f : s).push_back(p);
    sort(f.begin(), f.end());
    sort(s.begin(), s.end(),
         [](auto x, auto y) { return x.second > y.second; });
    f.insert(f.end(), s.begin(), s.end());
    int ta = 0, tb = 0;
    for(auto [a, b] : f) ta += a, tb = max(tb, ta) + b;
    return tb;
}
// 6. 三色河內塔: 1..n 號盤疊在 A, 依顏色分到三柱:
// n 號到 C, n-1 到 B, n-2 到 A, n-3 到 C ... (三柱循環), 大不能壓小
// 步數 T(n) = 2^(n-1) + T(n-2) = floor(2^(n+1) / 3)
void normal_move(int r, char f, char t) {
    cout << "ring " << r << " : " << f << " => " << t << '\n';
}
void super_move(int n, char A, char B, char C) { // 一般河內塔 A -> C
    if(n <= 0) return;
    super_move(n - 1, A, C, B);
    normal_move(n, A, C);
    super_move(n - 1, B, A, C);
}
void distribute(int n, char A, char B, char C) { // 呼叫 (n,'A','B','C')
    if(n <= 0) return;
    super_move(n - 1, A, C, B); // 小的 n-1 個先移到 B
    normal_move(n, A, C);       // n 號放到 C
    distribute(n - 2, B, C, A); // n-1 留在 B, 剩下從 B 繼續分
}
// 6b. 變形: 每種大小各 3 個 (三色), 共 3n 個疊在 A, 每層由上到下
// A 色, B 色, C 色; 同大小可互疊. 目標各色回到同名柱. 上面那個
// distribute(3n) 也對 (8^n 步), 要步數少用這個 (約 3^n 步)
vector<pair<char, char>> mv; // 移動紀錄 {從, 到}
void step(char x, char y, int t = 1) { while(t--) mv.push_back({x, y}); }
// 上面 k 層從 a 經 b 搬到 c, 每層內順序不變
void keep(int k, char a, char b, char c) {
    if(k == 0) return;
    keep(k - 1, a, b, c), step(a, b, 3);
    keep(k - 1, c, b, a), step(b, c, 3);
    keep(k - 1, a, b, c);
}
void tri_hanoi(int n, char a, char b, char c) { // (n,'A','B','C')
    if(n == 0) return;
    if(n == 1) { step(a, c), step(a, b, 2), step(c, a), step(b, c); return; }
    keep(n - 1, a, b, c), step(a, b, 3); // 最底層到 b, z 在上
    keep(n - 1, c, b, a), step(b, c, 3); // 再到 c, x 在上
    keep(n - 1, a, c, b), step(c, a);    // x 回 a
    keep(n - 1, b, c, a), step(c, b);    // y 到 b, z 留 c
    tri_hanoi(n - 1, a, b, c);
}
// 7. 其他常見課本題
// 動態中位數: 大根堆存較小的一半, 小根堆存較大的一半,
//   保持大根堆多 0 或 1 個, 中位數 = 大根堆頂
// 第 k 小: nth_element(a, a + k, a + n), 平均 O(n)
// Gray code: 第 i 個是 i ^ (i >> 1)
// 多數元素 (出現 > n/2 次, Boyer-Moore): cnt 為 0 時換候選, 同 +1 異 -1
// 最近點對見 2D Template; 逆序數見 Inversions; Huffman 見 Greedy Classics
