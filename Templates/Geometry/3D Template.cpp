// 3D 向量 + 旋轉 (T, eps, sgn 同 2D Template)
struct P3 {
    T x, y, z;
    P3 operator+(P3 o) const { return {x + o.x, y + o.y, z + o.z}; }
    P3 operator-(P3 o) const { return {x - o.x, y - o.y, z - o.z}; }
    P3 operator*(T k) const { return {x * k, y * k, z * k}; }
};
T dot(P3 a, P3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
P3 cross(P3 a, P3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x};
}
T abs(P3 a) { return sqrtl(dot(a, a)); }
// 點 p 到平面 (過 a, 法向量 n) 的有號距離
T dis_plane(P3 p, P3 a, P3 n) { return dot(p - a, n) / abs(n); }
// 四面體體積 = |dot(b - a, cross(c - a, d - a))| / 6
// Rodrigues: v 繞單位向量 k 逆時針轉 th (右手定則)
P3 rot(P3 v, P3 k, T th) {
    return v * cosl(th) + cross(k, v) * sinl(th) +
           k * (dot(k, v) * (1 - cosl(th)));
}
// 矩陣形式 R = I + sin(th) K + (1 - cos(th)) K^2,
// K = [[0, -kz, ky], [kz, 0, -kx], [-ky, kx, 0]]
// 旋轉不改長度: |R^t v| = |v|; 轉 t 次 = 轉 t*th, 角度可 mod 2PI
// 角度 = 2PI * p / q 時, R^q = I (週期 q, 可把次數 mod q)
