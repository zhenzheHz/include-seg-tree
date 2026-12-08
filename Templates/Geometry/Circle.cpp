// 需要 2D Template. 圓 = 圓心 o, 半徑 r
// 1. 直線 ab 和圓的交點 (0, 1, 2 個); 線段的話再用 on_seg 過濾
vector<P> circle_line(P o, T r, P a, P b) {
    P d = b - a;
    P h = a + d * (dot(o - a, d) / dot(d, d)); // 垂足
    T t = r * r - dot(o - h, o - h);
    if(sgn(t) < 0) return {};
    if(sgn(t) == 0) return {h};
    P u = d * (sqrtl(t) / abs(d));
    return {h - u, h + u};
}
// 2. 兩圓交點 (0, 1, 2 個), 同心圓回傳空
// x = 交點連線到 o1 的距離 (沿 o1 -> o2 方向), y = 交點到連線的距離
vector<P> circle_circle(P o1, T r1, P o2, T r2) {
    P d = o2 - o1;
    T L = abs(d);
    if(sgn(L) == 0 || sgn(L - r1 - r2) > 0) return {};
    if(sgn(L - fabsl(r1 - r2)) < 0) return {};
    T x = (L * L + r1 * r1 - r2 * r2) / (2 * L);
    T y = sqrtl(max<T>(0, r1 * r1 - x * x));
    P m = o1 + d * (x / L), u = P{-d.y, d.x} * (y / L);
    if(sgn(y) == 0) return {m};
    return {m - u, m + u};
}
// 3. 圓外一點 p 到圓的切點: 以 p 為圓心、切線長為半徑的圓和原圓的交點
vector<P> tangent_pts(P o, T r, P p) {
    T L2 = dot(p - o, p - o);
    if(sgn(L2 - r * r) < 0) return {}; // p 在圓內
    T len = sqrtl(max<T>(0, L2 - r * r)); // 切線長
    return circle_circle(o, r, p, len);
}
// 4. 兩圓交集面積: 兩個弓形相加, 弓形 = 扇形 - 三角形
T circle_inter_area(P o1, T r1, P o2, T r2) {
    T d = abs(o1 - o2);
    if(d >= r1 + r2) return 0;
    T rm = min(r1, r2);
    if(d <= fabsl(r1 - r2)) return PI * rm * rm;
    T a1 = acosl((d * d + r1 * r1 - r2 * r2) / (2 * d * r1));
    T a2 = acosl((d * d + r2 * r2 - r1 * r1) / (2 * d * r2));
    return r1 * r1 * (a1 - sinl(2 * a1) / 2)
         + r2 * r2 * (a2 - sinl(2 * a2) / 2);
}
