// 遞迴太深: 送出前在 Linux 終端機 ulimit -s unlimited (只影響本機)
// pragma 放檔案最上面; target 只適用 x86, 不支援會 CE, 先上傳測
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,popcnt,lzcnt")
// 快讀 (輸入超過 1e6 個數字時用), 不能和 cin 混用
inline int read() {
    int x = 0, neg = 0; char c = getchar();
    while(c != '-' && (c < '0' || c > '9')) c = getchar();
    if(c == '-') neg = 1, c = getchar();
    while(c >= '0' && c <= '9')
        x = x * 10 + (c - '0'), c = getchar();
    return neg ? -x : x;
}
void print128(__int128 x) { // __int128 輸出
    if(x < 0) putchar('-'), x = -x;
    if(x > 9) print128(x / 10);
    putchar('0' + x % 10);
}
// 位元: x 為 64-bit 時一律用 ll 版本
// __builtin_popcountll(x)  1 的個數
// __builtin_ctzll(x)       尾端 0 個數 (x != 0)
// __builtin_clzll(x)       前導 0 個數 (x != 0)
// __lg(x)                  最高位 index = 63 - clzll
// __builtin_parityll(x)    1 的個數奇偶
// x & -x 最低位的 1;  x & (x - 1) 去掉最低位的 1
void sub_enum(int m) { // 枚舉 m 的所有非空子集 (由大到小)
    for(int s = m; s; s = (s - 1) & m) { /* ... */ }
}
// 所有 mask 的子集總共 3^n 個
// 讀到 EOF: while(cin >> x); 讀整行: getline(cin >> ws, s)
// 輸出小數: cout << fixed << setprecision(10) << ans;
// 指定 seed 對拍: mt19937_64 rng(seed);
// multiset 刪一個: ms.erase(ms.find(x)); erase(x) 會全刪
// 比較浮點: fabs(a - b) < eps; 排序 cmp 必須是嚴格弱序
