using T = long double;
const T eps = 1e-9, PI = acosl(-1);
int sgn(T x) { return (x > eps) - (x < -eps); }
struct P {
    T x, y;
    P operator+(P o) const { return {x + o.x, y + o.y}; }
    P operator-(P o) const { return {x - o.x, y - o.y}; }
    P operator*(T k) const { return {x * k, y * k}; }
    P operator/(T k) const { return {x / k, y / k}; }
    bool operator==(P o) const {
        return x == o.x && y == o.y;
    }
};
T dot(P a, P b) { return a.x * b.x + a.y * b.y; }
T cross(P a, P b) { return a.x * b.y - a.y * b.x; }
T abs(P a) { return sqrtl(dot(a, a)); }
// 1: 逆時針, -1: 順時針, 0: 共線
int ori(P a, P b, P c) { return sgn(cross(b - a, c - a)); }
P rot(P a, T th) { // 逆時針轉 th
    T c = cosl(th), s = sinl(th);
    return {a.x * c - a.y * s, a.x * s + a.y * c};
}
// a 轉到 b 的有向角 (-PI, PI]
T angle(P a, P b) { return atan2l(cross(a, b), dot(a, b)); }
bool on_seg(P p, P a, P b) {
    return ori(a, b, p) == 0 && sgn(dot(a - p, b - p)) <= 0;
}
// 線段 ab, cd 是否相交 (含端點)
bool seg_inter(P a, P b, P c, P d) {
    int o1 = ori(a, b, c), o2 = ori(a, b, d);
    int o3 = ori(c, d, a), o4 = ori(c, d, b);
    if(o1 * o2 < 0 && o3 * o4 < 0) return true;
    return on_seg(c, a, b) || on_seg(d, a, b)
        || on_seg(a, c, d) || on_seg(b, c, d);
}
// 直線 ab, cd 交點, 需 cross(b - a, d - c) != 0
P line_inter(P a, P b, P c, P d) {
    T t = cross(c - a, d - c) / cross(b - a, d - c);
    return a + (b - a) * t;
}
T dis_line(P p, P a, P b) {
    return fabsl(cross(b - a, p - a)) / abs(b - a);
}
T dis_seg(P p, P a, P b) {
    if(sgn(dot(p - a, b - a)) <= 0) return abs(p - a);
    if(sgn(dot(p - b, a - b)) <= 0) return abs(p - b);
    return dis_line(p, a, b);
}
T seg_seg(P a, P b, P c, P d) {
    if(seg_inter(a, b, c, d)) return 0;
    return min({dis_seg(a, c, d), dis_seg(b, c, d),
                dis_seg(c, a, b), dis_seg(d, a, b)});
}
T area(const vector<P> &v) { // 有向面積, 逆時針為正
    T s = 0; int n = v.size();
    for(int i = 0; i < n; i++)
        s += cross(v[i], v[(i + 1) % n]);
    return s / 2;
}
// 1: 內部, 0: 邊上, -1: 外部
int in_poly(P p, const vector<P> &v) {
    bool in = 0; int n = v.size();
    for(int i = 0; i < n; i++) {
        P a = v[i], b = v[(i + 1) % n];
        if(on_seg(p, a, b)) return 0;
        if((a.y > p.y) == (b.y > p.y)) continue;
        T x = a.x + (b.x - a.x) * (p.y - a.y) / (b.y - a.y);
        if(p.x < x) in ^= 1;
    }
    return in ? 1 : -1;
}
vector<P> hull(vector<P> v) { // Andrew, 逆時針, 不含共線點
    sort(v.begin(), v.end(), [](P a, P b) {
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    });
    v.erase(unique(v.begin(), v.end()), v.end());
    if(v.size() <= 2) return v;
    vector<P> h;
    for(int t = 0; t < 2; t++) {
        int st = h.size();
        for(P p : v) {
            while((int)h.size() >= st + 2 &&
                  ori(h[h.size() - 2], h.back(), p) <= 0)
                h.pop_back();
            h.push_back(p);
        }
        h.pop_back(), reverse(v.begin(), v.end());
    }
    return h;
}
T diameter(const vector<P> &h) { // 旋轉卡尺: 凸包最遠點對
    int n = h.size();
    if(n <= 2) return n < 2 ? 0 : abs(h[0] - h[1]);
    T res = 0;
    for(int i = 0, j = 1; i < n; i++) {
        P e = h[(i + 1) % n] - h[i];
        while(sgn(cross(e, h[(j + 1) % n] - h[j])) > 0)
            j = (j + 1) % n;
        res = max({res, abs(h[i] - h[j]),
                   abs(h[(i + 1) % n] - h[j])});
        // 最小寬度: 對 i 取 min(cross(e, h[j] - h[i]) / abs(e))
    }
    return res;
}
T closest_pair(vector<P> v) { // O(n log n)
    sort(v.begin(), v.end(),
         [](P a, P b) { return a.x < b.x; });
    set<pair<T, T>> s; T d = 1e18; // {y, x}
    for(int i = 0, l = 0; i < (int)v.size(); i++) {
        for(; l < i && v[i].x - v[l].x >= d; l++)
            s.erase({v[l].y, v[l].x});
        auto it = s.lower_bound({v[i].y - d, -1e18});
        for(; it != s.end() && it->first < v[i].y + d; it++)
            d = min(d, abs(v[i] - P{it->second, it->first}));
        s.insert({v[i].y, v[i].x});
    }
    return d;
}
P circum(P a, P b, P c) { // 外心
    P u = b - a, v = c - a;
    T uu = dot(u, u), vv = dot(v, v);
    P num = {v.y * uu - u.y * vv, u.x * vv - v.x * uu};
    return a + num / (2 * cross(u, v));
}
pair<P, T> mec(vector<P> v) { // 最小覆蓋圓, 期望 O(n)
    shuffle(v.begin(), v.end(), mt19937(7122));
    P o = v[0]; T r = 0;
    auto out = [&](P p) { return abs(p - o) > r + eps; };
    for(int i = 1; i < (int)v.size(); i++) if(out(v[i])) {
        o = v[i], r = 0;
        for(int j = 0; j < i; j++) if(out(v[j])) {
            o = (v[i] + v[j]) / 2, r = abs(v[i] - o);
            for(int k = 0; k < j; k++) if(out(v[k])) {
                o = circum(v[i], v[j], v[k]);
                r = abs(v[i] - o);
            }
        }
    }
    return {o, r};
}
