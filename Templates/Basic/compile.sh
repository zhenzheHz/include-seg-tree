# 平常: 警告全開, -DLOCAL 會啟用 debug.h
g++ -std=c++17 -O2 -Wall -Wextra -Wshadow -DLOCAL a.cpp -o a
# 抓 bug: 越界 / 溢位 / UB 檢查 (慢 2~5 倍, 只在本機用)
g++ -std=c++17 -g -DLOCAL -fsanitize=address,undefined \
    -D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC a.cpp -o a
# -D_GLIBCXX_DEBUG: vector/string 的 [] 越界, 空容器 front/pop/top,
#   失效的 iterator, sort 的 cmp 不是嚴格弱序
# address: 陣列越界, 用到已釋放的記憶體; undefined: int 溢位,
#   除以 0, 位移超過 63, 陣列 index 為負
# -ftrapv: signed overflow 直接 abort (不想開 sanitizer 時用)
ulimit -s unlimited             # 深遞迴 segfault 時 (只影響這個 shell)
time ./a < in                   # 計時
for i in *.in; do echo "== $i"; ./a < $i; done   # 跑所有測資
diff <(./a < in) out            # 比對答案, 沒輸出就是一樣
# 對拍: gen 產測資, brute 是暴力解
for i in $(seq 1 1000); do
    ./gen $i > in; ./a < in > o1; ./brute < in > o2
    cmp -s o1 o2 || { echo "diff at $i"; break; }
done
