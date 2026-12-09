// 稀疏矩陣: 只存非 0 項 (r, c, v), 依 (r, c) 排序 (row-major), 0-indexed
struct Sparse {
    int n, m; // n 列 m 行
    vector<array<long long, 3>> a; // {r, c, v}
};
// 快速轉置 O(m + t): cnt[c] 算出每一行在結果中的起點
Sparse transpose(const Sparse &A) {
    Sparse B{A.m, A.n, vector<array<long long, 3>>(A.a.size())};
    vector<int> st(A.m + 1, 0);
    for(auto &e : A.a) st[e[1] + 1]++;
    for(int i = 0; i < A.m; i++) st[i + 1] += st[i];
    for(auto &e : A.a) B.a[st[e[1]]++] = {e[1], e[0], e[2]};
    return B;
}
// 乘法 A(n*k) * B(k*m): B 依列分組, A 的每一列累加到暫存列
// 時間約 (A 每個非 0 項 x B 對應列的非 0 數), 再加 O(B.m) 的暫存列
Sparse mul(const Sparse &A, const Sparse &B) {
    Sparse C{A.n, B.m, {}};
    vector<int> rs(B.n + 1, 0); // B 第 r 列在 B.a 的 [rs[r], rs[r+1])
    for(auto &e : B.a) rs[e[0] + 1]++;
    for(int i = 0; i < B.n; i++) rs[i + 1] += rs[i];
    vector<long long> acc(B.m, 0);
    vector<int> used;
    for(size_t i = 0; i < A.a.size();) {
        size_t j = i;
        for(; j < A.a.size() && A.a[j][0] == A.a[i][0]; j++)
            for(int k = rs[A.a[j][1]]; k < rs[A.a[j][1] + 1]; k++) {
                if(acc[B.a[k][1]] == 0) used.push_back(B.a[k][1]);
                acc[B.a[k][1]] += A.a[j][2] * B.a[k][2];
            }
        sort(used.begin(), used.end());
        used.erase(unique(used.begin(), used.end()), used.end());
        for(int c : used) {
            if(acc[c]) C.a.push_back({A.a[i][0], c, acc[c]});
            acc[c] = 0;
        }
        used.clear(), i = j;
    }
    return C;
}
