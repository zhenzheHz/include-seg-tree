// 主席樹: 區間第 k 小. 值先離散化到 [1, m]
// rt[0] = 0, rt[i] = ins(rt[i - 1], 1, m, a[i]);
// [l, r] 第 k 小 = kth(rt[l - 1], rt[r], 1, m, k)
struct PST {
    struct Node { int32_t l, r; int cnt; };
    vector<Node> t = {{0, 0, 0}};
    int ins(int pre, int l, int r, int p) {
        int cur = t.size(), x;
        t.push_back(t[pre]), t[cur].cnt++;
        if(l == r) return cur;
        int m = (l + r) / 2;
        if(p <= m) x = ins(t[pre].l, l, m, p), t[cur].l = x;
        else x = ins(t[pre].r, m + 1, r, p), t[cur].r = x;
        return cur;
    }
    int kth(int u, int v, int l, int r, int k) {
        if(l == r) return l;
        int m = (l + r) / 2;
        int c = t[t[v].l].cnt - t[t[u].l].cnt;
        if(k <= c) return kth(t[u].l, t[v].l, l, m, k);
        return kth(t[u].r, t[v].r, m + 1, r, k - c);
    }
};
// 可持久化區間加值 + 區間和 (標記永久化), 版本 rt[0] = 0 為全 0
// rt[i] = upd(rt[j], 1, n, l, r, v); qry(rt[i], 1, n, l, r)
struct PLST {
    struct Node { int32_t l, r; int sum, tag; };
    vector<Node> t = {{0, 0, 0, 0}};
    int upd(int pre, int l, int r, int ql, int qr, int v) {
        int cur = t.size(), x;
        t.push_back(t[pre]);
        t[cur].sum += v * (min(r, qr) - max(l, ql) + 1);
        if(ql <= l && r <= qr) return t[cur].tag += v, cur;
        int m = (l + r) / 2;
        // 先存到 x: push_back 可能讓 t[cur] 的參考失效
        if(ql <= m) {
            x = upd(t[cur].l, l, m, ql, qr, v);
            t[cur].l = x;
        }
        if(qr > m) {
            x = upd(t[cur].r, m + 1, r, ql, qr, v);
            t[cur].r = x;
        }
        return cur;
    }
    int qry(int p, int l, int r, int ql, int qr,
            int acc = 0) {
        if(qr < l || r < ql) return 0;
        if(ql <= l && r <= qr)
            return t[p].sum + acc * (r - l + 1);
        int m = (l + r) / 2; acc += t[p].tag;
        return qry(t[p].l, l, m, ql, qr, acc)
             + qry(t[p].r, m + 1, r, ql, qr, acc);
    }
};
