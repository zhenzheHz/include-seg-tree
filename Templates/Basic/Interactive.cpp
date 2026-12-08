// 互動題: 和 judge 一問一答, 印出問題後要 flush judge 才收得到
// flush 的方法 (擇一):
//   cout << ... << endl;           endl = '\n' + flush
//   cout << ... << '\n' << flush;  或 cout.flush();
//   printf(...); fflush(stdout);   用 printf 時
// 注意:
// - 有 cin.tie(nullptr) 時 cin 不會自動 flush cout, 一定要手動
// - 不要用一次讀完全部輸入的快讀 (fread / getchar_unlocked 自己的
//   buffer), 輸入還沒給完會卡住; 用 cin / scanf
// - judge 回 -1 (問錯或問太多次) 要立刻 exit(0), 不然會 TLE 或 WA
// - 最後的答案也要 flush
int ask(int x) {
    cout << "? " << x << endl;
    int r; cin >> r;
    if(r == -1) exit(0);
    return r;
}
void answer(int x) { cout << "! " << x << endl; }
// 本機測試: 自己寫 judge, 用 pipe 把兩個程式接起來:
// mkfifo f; ./judge < f | ./a.out > f
