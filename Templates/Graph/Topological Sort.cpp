// 拓樸排序 (Kahn), 1-based, O((n + m) log n)
// min-heap: 字典序最小; 不需要字典序就改成 queue
// 回傳長度 < n 表示有環
vector<int> g[MAXN];
int indeg[MAXN];
vector<int> topo(int n) {
    priority_queue<int, vector<int>, greater<>> pq;
    for(int i = 1; i <= n; i++) if(!indeg[i]) pq.push(i);
    vector<int> res;
    while(!pq.empty()) {
        int cur = pq.top(); pq.pop();
        res.push_back(cur);
        for(int nxt : g[cur])
            if(--indeg[nxt] == 0) pq.push(nxt);
    }
    return res;
}
// 陷阱: 若要求「1 盡量前面, 其次 2 盡量前面, ...」(不是字典序最小)
// 要建反圖, 用 max-heap 跑 topo, 再把結果 reverse
