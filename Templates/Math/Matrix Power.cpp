// 矩陣快速冪 O(d^3 log k), mod MOD
// 走 k 步的路徑數 (AtCoder DP R Walk): 鄰接矩陣 A^k 的 (u, v)
// 恰好 k 條邊的最短路: 乘法改成 c = min(c, a + b), 初值 INF
struct Mat {
    int d;
    vector<vector<int>> a;
    Mat(int d, bool id = 0) : d(d), a(d, vector<int>(d)) {
        if(id) for(int i = 0; i < d; i++) a[i][i] = 1;
    }
    Mat operator*(const Mat &o) const {
        Mat c(d);
        for(int i = 0; i < d; i++)
        for(int k = 0; k < d; k++) if(a[i][k])
            for(int j = 0; j < d; j++) {
                int &x = c.a[i][j];
                x = (x + a[i][k] * o.a[k][j]) % MOD;
            }
        return c;
    }
};
Mat power(Mat b, int k) {
    Mat r(b.d, 1);
    for(; k; k >>= 1, b = b * b) if(k & 1) r = r * b;
    return r;
}
// 線性遞推 f(i) = c[0] f(i-1) + ... + c[d-1] f(i-d)
// 給 f(0..d-1), 求 f(k). 第一列放 c, 其餘是往下平移
int linear_rec(const vector<int> &c, const vector<int> &f,
               int k) {
    int d = c.size();
    if(k < d) return f[k];
    Mat A(d);
    for(int j = 0; j < d; j++) A.a[0][j] = c[j];
    for(int i = 1; i < d; i++) A.a[i][i - 1] = 1;
    A = power(A, k - d + 1);
    // [f(k), ..., f(k-d+1)] = A^(k-d+1) [f(d-1), ..., f(0)]
    int res = 0;
    for(int j = 0; j < d; j++)
        res = (res + A.a[0][j] * f[d - 1 - j]) % MOD;
    return res;
}
