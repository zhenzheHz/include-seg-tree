// 西元 y/m/d 是星期幾 (Sakamoto), 0 = 日, 1 = 一, ..., 6 = 六
// 格里曆 (1582/10/15 之後的現行曆法), y >= 1
int day_of_week(int y, int m, int d) {
    static const int t[] = {0,3,2,5,0,3,5,1,4,6,2,4};
    if(m < 3) y--; // 1, 2 月當成前一年的 13, 14 月
    return (y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7;
}
bool leap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}
int mdays(int y, int m) { // 該月有幾天
    if(m == 2) return 28 + leap(y);
    return 30 + ((m + m / 8) & 1); // 1~7 單數月, 8~12 雙數月 31
}
// 0001/01/01 為第 0 天 (週一). 兩日期差幾天 = days(b) - days(a)
// 星期也可用 days(y, m, d) % 7: 0 = 一, ..., 6 = 日
int days(int y, int m, int d) {
    static const int cum[] = {0, 31, 59, 90, 120, 151,
                              181, 212, 243, 273, 304, 334};
    int p = y - 1;
    int res = p * 365 + p / 4 - p / 100 + p / 400;
    return res + cum[m - 1] + (m > 2 && leap(y)) + d - 1;
}
