// SOS DP (子集和), O(B 2^B)
// sub[mask] = sum a[x] (x 是 mask 的子集)
// sup[mask] = sum a[x] (x 是 mask 的超集合)
// 由 sub 還原 a (逆運算): 把 += 改成 -=
const int B = 20;
int sub[1 << B], sup[1 << B];
void sos() { // 先對每個 a[i] 做 sub[a[i]]++, sup[a[i]]++
    for(int b = 0; b < B; b++)
        for(int mask = 0; mask < (1 << B); mask++)
            if(mask >> b & 1) sub[mask] += sub[mask ^ 1 << b];
            else sup[mask] += sup[mask ^ 1 << b];
}
// 例 (CSES Bit Problem): 對每個 x = a[i] 求有幾個 j 滿足
// x | a[j] == x  -> sub[x]
// x & a[j] == x  -> sup[x]
// x & a[j] != 0  -> n - sub[~x & ((1 << B) - 1)]
