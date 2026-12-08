// [1, n] 中不被任何 p[i] 整除的個數, O(2^k k)
// 被至少一個整除 = n - 結果
// [l, r] 的答案 = f(r) - f(l - 1)
int pie(int n, const vector<int> &p) {
    int k = p.size(), res = 0;
    for(int mask = 0; mask < (1 << k); mask++) {
        __int128 l = 1;
        for(int i = 0; i < k && l <= n; i++)
            if(mask >> i & 1)
                l = l / gcd((int)l, p[i]) * p[i];
        int s = __builtin_popcountll(mask) & 1 ? -1 : 1;
        res += s * (int)(n / l);
    }
    return res;
}
