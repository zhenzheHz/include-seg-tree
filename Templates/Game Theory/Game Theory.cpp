// 推導 SOP:
// (1) 定義狀態, 不能動的人輸 (終態 = 必敗)
// (2) 寫暴力算 win / sg, 印前 50~100 項
// (3) 找規律: 週期、mod k、Fibonacci、2 的冪、奇偶、sg = n 本身
// (4) 猜出的公式跟暴力對拍後再送
// 論證技巧: 每步固定消耗 1 單位 -> 只看總步數奇偶;
// 對稱/配對策略 (後手模仿); 策略竊取 (先手多走一步不會更差 -> 先手勝);
// 局面拆成獨立的幾塊 -> 各算 sg 再 xor
// 1. 必勝/必敗: 能走到任一必敗態 -> 必勝; 只能走到必勝態 -> 必敗
// 例: n 顆石子, 每次拿 moves 中的一個數量, 不能拿的人輸
bool win[MAXN];
void calc_win(int n, const vector<int> &moves) {
    for(int i = 0; i <= n; i++) {
        win[i] = 0;
        for(int m : moves)
            if(m <= i && !win[i - m]) win[i] = 1;
    }
}
// 2. SG: 多個獨立的遊戲, 每回合選其中一個走一步, 不能走的人輸
// sg(x) = mex{ sg(y) : x 走一步到 y }, 終態 sg = 0
// 整體先手必勝 <=> 各遊戲 sg 值 xor 起來 != 0
int sg[MAXN];
void calc_sg(int n, const vector<int> &moves) {
    for(int i = 0; i <= n; i++) {
        // mex <= 選擇數, 所以 seen 開 moves.size() + 1
        vector<bool> seen(moves.size() + 1, 0);
        for(int m : moves)
            if(m <= i && sg[i - m] <= (int)moves.size())
                seen[sg[i - m]] = 1;
        sg[i] = 0;
        while(seen[sg[i]]) sg[i]++;
    }
}
// 3. 常見結論 (先手必勝的條件)
// Nim (每次從一堆拿任意個): a1 ^ a2 ^ ... ^ an != 0
// 一堆每次拿 1..k 個: 先手勝 <=> n % (k + 1) != 0
// 多堆時 sg = a % (k + 1)
// 階梯 Nim (石子只能往下一階移, 第 0 階不能動): 奇數階做 Nim
// Misere Nim (拿走最後一個的輸): 全部堆都是 1 時, 堆數為偶數必勝;
//   否則同一般 Nim (xor != 0)
// Wythoff (兩堆 a <= b, 一堆拿任意個或兩堆拿一樣多):
//   必敗 <=> a == floor((b - a) * (1 + sqrt(5)) / 2)
// 對稱策略: 後手模仿先手 (圓形/對稱盤面常見)
// 狀態太大 (n 到 1e18): 先寫暴力印前 50 項, 找週期或規律再對拍
