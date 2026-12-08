// Gomory-Hu (Gusfield), 無向圖, 0-based, n - 1 次 Dinic
// 回傳樹邊 {u, v, cut}; 任兩點最小割 = 樹上兩點路徑的最小邊權
// es: {u, v, w}
using A3 = array<int, 3>;
vector<A3> gomory_hu(int n, const vector<A3> &es) {
    vector<int> pa(n, 0);
    vector<A3> tree;
    for(int i = 1; i < n; i++) {
        Dinic d(n);
        for(auto [u, v, w] : es)
            d.add(u, v, w), d.add(v, u, w);
        tree.push_back({i, pa[i], d.flow(i, pa[i])});
        for(int j = i + 1; j < n; j++)
            if(pa[j] == pa[i] && d.lv[j] >= 0) pa[j] = i;
    }
    return tree;
}
