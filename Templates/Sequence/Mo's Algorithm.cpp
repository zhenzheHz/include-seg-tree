// 莫隊 O((n + q) sqrt n), 0-based 閉區間
// 實作 add / sub 維護 cur
// 用普通莫隊 (加、刪都是 O(1)), cnt[x] = x 出現次數:
// - 幾種不同的數: cnt 從 0 變 1 時 +1, 1 變 0 時 -1
// - 相等的數對個數 sum C(cnt, 2): 加入時 cur += cnt[x] (加之前)
// - sum cnt^2 / 出現恰 k 次 (或 >= k 次) 的數有幾種
// - 眾數的出現次數: 再開 num[c] = 出現 c 次的數有幾種,
//   刪 x 時若 num[cnt[x]] == 1 且 cur == cnt[x] 則 cur--
// - xor 為 k 的子陣列數: 改成對前綴 xor 做,
//   加入 p 時 cur += cnt[p ^ k]
// - mex / 第 k 小: 加刪 O(1), 詢問用值域分塊 O(sqrt n)
// 刪除不好做 (max、最大值 * 次數) -> 用回滾莫隊
int n, q, a[MAXN], ans[MAXN], cur;
struct Q { int l, r, id; } qs[MAXN];
void add(int x) {}
void sub(int x) {}
void mo() {
    int B = max<int>(1, n / sqrt(q + 1));
    sort(qs, qs + q, [&](Q x, Q y) {
        if(x.l / B != y.l / B) return x.l < y.l;
        return (x.l / B & 1) ? x.r > y.r : x.r < y.r;
    });
    int l = 0, r = -1;
    for(int i = 0; i < q; i++) {
        while(l > qs[i].l) add(a[--l]);
        while(r < qs[i].r) add(a[++r]);
        while(l < qs[i].l) sub(a[l++]);
        while(r > qs[i].r) sub(a[r--]);
        ans[qs[i].id] = cur;
    }
}
