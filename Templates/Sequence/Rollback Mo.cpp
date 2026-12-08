// 回滾莫隊 (只加不刪), O(n sqrt q)
// 什麼時候用: 加入一個數好維護, 刪掉很難. 例: 維護 max, 加入時取
//   max 就好, 但刪掉後不知道要變回多少. 普通莫隊的 l, r 都會來回移動,
//   一定要刪除; 回滾莫隊讓 r 只往右, l 每次重來, 只需要「加」
// 做法: 序列切成大小 B 的塊, 左端點 ql 在同一塊的詢問一起處理,
//   這塊的塊尾叫 R. 每個詢問拆成左段 [ql, R] 和右段 (R, qr]:
//   - 右段: 同一塊的詢問依 qr 排序, r 只會往右加, 從不刪
//   - 左段: 長度 < B, 每個詢問都從 R 往左暴力加到 ql, 記下答案後
//     「回滾」: 用 undo 把 cnt 改回去, cur 直接設回加左段前的備份
//   qr <= R (詢問整個在同一塊) 時右段是空的, 只有左段
//   換下一塊時把右段也 undo 掉, 從空的重新開始
// 要改的地方: add (加入並更新 cur), undo (只還原 cnt, 不管 cur)
// 常見用回滾莫隊 (只加不刪) 的:
// - max(值 * 出現次數) (歷史研究, 下面的例子)
// - 相同的數最遠距離 max(j - i), a[i] = a[j]: 記每個值的
//   最左 / 最右位置, 加入時用它更新 cur; undo 時把位置改回去
// - 最長連續值域段 (例: 區間內 x, x+1, ..., x+k 都出現的最大 k):
//   加 x 時接上 x - 1 和 x + 1 的段 (同 DSU 合併), undo 時撤銷
// - 眾數 (值本身, 有平手規則時): 加入時比較就好, 刪不回去
// 只刪不加的 (例: mex) 見下面第二個版本
// 例 (JOI 歷史研究): [l, r] 中 max(值 * 出現次數)
// a 已離散化成 0..n-1, val[x] 為原值; 0-based 閉區間
int n, q, a[MAXN], val[MAXN], cnt[MAXN], ans[MAXN], cur;
struct Q { int l, r, id; } qs[MAXN];
void add(int x) { cnt[x]++, cur = max(cur, cnt[x] * val[x]); }
void undo(int x) { cnt[x]--; } // cur 另外用備份還原
void mo_rollback() {
    int B = max<int>(1, n / sqrt(q + 1));
    sort(qs, qs + q, [&](Q x, Q y) {
        if(x.l / B != y.l / B) return x.l < y.l;
        return x.r < y.r;
    });
    for(int i = 0; i < q; ) {
        int blk = qs[i].l / B;
        int R = min(n, (blk + 1) * B) - 1; // 塊尾
        int r = R;
        cur = 0;
        for(; i < q && qs[i].l / B == blk; i++) {
            auto [ql, qr, id] = qs[i];
            while(r < qr) add(a[++r]); // 右半段 (R, r] 永久加入
            int keep = cur, to = min(qr, R);
            for(int j = ql; j <= to; j++) add(a[j]);
            ans[id] = cur;
            for(int j = ql; j <= to; j++) undo(a[j]);
            cur = keep;
        }
        for(int j = R + 1; j <= r; j++) undo(a[j]); // 清空
    }
}
// 只刪不加 (例: 區間 mex), O(n sqrt q). 加入 x 後 mex 不知道會
// 往上跳多少, 但刪掉 x 時若 cnt[x] 變 0, mex = min(mex, x) 很好做
// 做法 (和上面反過來): 左端點在同一塊 (塊頭 L) 的詢問依 qr 遞減,
//   每塊先把 [L, n-1] 全部放進去, 算出 mex
//   - 右邊: r 從 n-1 只往左刪到 qr, 不回滾
//   - 左邊: 從 L 刪到 ql - 1 (< B 個), 記答案後 undel
//     回滾, cur 還原
//   每塊重建一次 O(n), 共 n / B 塊
// a[i] > n 時先改成 n + 1 (不會影響 mex), cnt 開到 n + 2
void del(int x) { if(--cnt[x] == 0) cur = min(cur, x); }
void undel(int x) { cnt[x]++; } // cur 另外用備份還原
void mo_delete() {
    int B = max<int>(1, n / sqrt(q + 1));
    sort(qs, qs + q, [&](Q x, Q y) {
        if(x.l / B != y.l / B) return x.l < y.l;
        return x.r > y.r;
    });
    for(int i = 0; i < q; ) {
        int blk = qs[i].l / B, L = blk * B, r = n - 1;
        fill(cnt, cnt + n + 2, 0); // 重建: 放入 [L, n-1]
        for(int j = L; j < n; j++) cnt[a[j]]++;
        cur = 0;
        while(cnt[cur]) cur++;
        for(; i < q && qs[i].l / B == blk; i++) {
            auto [ql, qr, id] = qs[i];
            while(r > qr) del(a[r--]); // 右邊永久刪掉
            int keep = cur;
            for(int j = L; j < ql; j++) del(a[j]); // [L, ql)
            ans[id] = cur;
            for(int j = L; j < ql; j++) undel(a[j]);
            cur = keep;
        }
    }
}
