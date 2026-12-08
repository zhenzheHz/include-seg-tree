struct ST { // 0-based, op 需滿足重疊無影響 (max/min/gcd/and/or)
    vector<vector<int>> st;
    static int op(int a, int b) { return max(a, b); }
    ST(const vector<int> &v) {
        int n = v.size(), lg = __lg(n) + 1;
        st.assign(lg, v);
        for(int k = 1; k < lg; k++)
            for(int i = 0; i + (1 << k) <= n; i++)
                st[k][i] = op(st[k - 1][i],
                              st[k - 1][i + (1 << (k - 1))]);
    }
    int qry(int l, int r) { // [l, r]
        int k = __lg(r - l + 1);
        return op(st[k][l], st[k][r - (1 << k) + 1]);
    }
};
