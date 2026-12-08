#ifndef DEBUG_H
#define DEBUG_H
#include <bits/stdc++.h>
using namespace std;
// debug(a, v, p) -> [a, v, p] = [3, {1,2}, {'x',"s"}]
// 支援數字, char, string, bool, pair, 所有容器 (可巢狀)
template<class T> void _p(const T &x);
void _p(const string &s) { cerr << '"' << s << '"'; }
void _p(const char *s) { cerr << '"' << s << '"'; }
void _p(char c) { cerr << '\'' << c << '\''; }
void _p(bool b) { cerr << (b ? "true" : "false"); }
template<class A, class B> void _p(const pair<A, B> &p) {
    cerr << '{', _p(p.first), cerr << ',';
    _p(p.second), cerr << '}';
}
template<class T> void _p(const T &x) {
    if constexpr(is_arithmetic_v<T>) cerr << x;
    else {
        int f = 0;
        cerr << '{';
        for(auto &&i : x) cerr << (f++ ? "," : ""), _p(i);
        cerr << '}';
    }
}
template<class... T> void _print(const T &...v) {
    int f = 0;
    ((cerr << (f++ ? ", " : ""), _p(v)), ...);
    cerr << "]\n";
}
#ifndef ONLINE_JUDGE
#define debug(x...) cerr << "[" << #x << "] = [", _print(x)
#else
#define debug(x...)
#endif
#endif
