// 三維偏序 O(n log^2 n), c 值域 [1, K]
// 對每個 i 求 j != i 且 a_j <= a_i, b_j <= b_i, c_j <= c_i
// 的個數. 依 (a, b, c) 排序並合併相同點成 e[0..m-1]
// (cnt = 重數), 呼叫 cdq(0, m - 1)
// 該點答案 = res + cnt - 1
struct E { int a, b, c, cnt, res; } e[MAXN];
int K, bit[MAXN];
void add(int i, int v) {
    for(; i <= K; i += i & -i) bit[i] += v;
}
int qry(int i) {
    int r = 0;
    for(; i; i -= i & -i) r += bit[i];
    return r;
}
void cdq(int l, int r) {
    if(l == r) return;
    int mid = (l + r) / 2, j = l;
    cdq(l, mid), cdq(mid + 1, r); // 遞迴後兩半各自依 b 排序
    for(int i = mid + 1; i <= r; i++) {
        for(; j <= mid && e[j].b <= e[i].b; j++)
            add(e[j].c, e[j].cnt);
        e[i].res += qry(e[i].c);
    }
    for(int i = l; i < j; i++) add(e[i].c, -e[i].cnt);
    inplace_merge(e + l, e + mid + 1, e + r + 1,
                  [](E x, E y) { return x.b < y.b; });
}
