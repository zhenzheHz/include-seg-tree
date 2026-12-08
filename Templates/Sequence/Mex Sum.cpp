// 所有子區間 mex 的總和, O(n log^2 n), 1-based
// 枚舉右端點 r, last[v] = v 在 a[1..r] 最後出現的位置 (沒出現 = 0)
// mex(l, r) > v <=> 0..v 都在 [l, r] 出現
//               <=> l <= min(last[0..v])
// => sum_l mex(l, r) = sum_{v=0}^{n} min(last[0..v])
//    (last 的前綴 min 的總和)
// 線段樹開在值域 [0, n], 單點改 last, 維護前綴 min 和 (樓房重建)
// sum[p] = 只看這個節點時的前綴 min 和
struct SegTree {
    #define ls (p << 1)
    #define rs (p << 1 | 1)
    int mn[MAXN << 2], sum[MAXN << 2];
    // 前面的前綴 min 是 m 時, [l, r] 這段的前綴 min 和, O(log n)
    int calc(int l, int r, int p, int m) {
        if(l == r) return min(mn[p], m);
        int mid = (l + r) >> 1;
        if(m <= mn[ls]) { // 左半全是 m
            int len = mid - l + 1;
            return m * len + calc(mid + 1, r, rs, m);
        }
        return calc(l, mid, ls, m) + sum[p] - sum[ls];
    }
    void update(int l, int r, int p, int idx, int val) {
        if(l == r) return mn[p] = sum[p] = val, void();
        int mid = (l + r) >> 1;
        if(idx <= mid) update(l, mid, ls, idx, val);
        else update(mid + 1, r, rs, idx, val);
        mn[p] = min(mn[ls], mn[rs]);
        sum[p] = sum[ls] + calc(mid + 1, r, rs, mn[ls]);
    }
    #undef ls
    #undef rs
} tree;
int n, a[MAXN];
int mex_sum() { // tree 要是全 0 (多筆測資記得清)
    int ans = 0;
    for(int r = 1; r <= n; r++) {
        // a[r] > n 不影響 mex
        if(a[r] <= n) tree.update(0, n, 1, a[r], r);
        ans += tree.sum[1];
    }
    return ans;
}
