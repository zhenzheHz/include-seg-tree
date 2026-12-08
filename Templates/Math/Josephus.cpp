// Josephus: n 人圍一圈 (0..n-1), 從 0 開始數, 數到第 k 個就刪掉,
// 下一個人重新從 1 數. 最後剩下誰 (0-based)
// 刪掉一人後重新編號: J(1) = 0, J(n) = (J(n - 1) + k) % n, O(n)
int josephus(int n, int k) {
    int r = 0;
    for(int i = 2; i <= n; i++) r = (r + k) % i;
    return r;
}
// n 很大 (1e18) 但 k 小: 一次刪掉一整圈的 n / k 人, O(k log n)
int josephus_big(int n, int k) {
    if(n == 1) return 0;
    if(k == 1) return n - 1;
    if(k > n) return (josephus_big(n - 1, k) + k) % n;
    int r = josephus_big(n - n / k, k) - n % k;
    if(r < 0) r += n;
    else r += r / (k - 1);
    return r;
}
// 依序輸出被刪的人, 需要 BIT (用 kth 找第幾個還活著的), O(n log n)
vector<int> josephus_order(int n, int k) {
    BIT bit(n);
    for(int i = 1; i <= n; i++) bit.add(i, 1);
    vector<int> res;
    for(int m = n, pos = 0; m > 0; m--) {
        pos = (pos + k - 1) % m; // 剩下的第 pos 個 (0-based)
        int p = bit.kth(pos + 1);
        res.push_back(p - 1), bit.add(p, -1);
    }
    return res;
}
