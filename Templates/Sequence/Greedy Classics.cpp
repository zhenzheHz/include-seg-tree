// 區間皆為閉區間 [l, r]; 貪心正確性多用「交換論證」證明
// 1. 選最多個互不重疊的區間: 依右端點排序, 能選就選
int max_disjoint(vector<pair<int, int>> v) { // {l, r}
    sort(v.begin(), v.end(), [](auto &a, auto &b) {
        return a.second < b.second;
    });
    int cnt = 0, last = -INF;
    for(auto [l, r] : v) if(l > last) cnt++, last = r;
    return cnt;
}
// 2. 最少幾間會議室 (= 同一時間最多重疊幾個): 依左端點排序,
// min-heap 存各房間的結束時間
int min_rooms(vector<pair<int, int>> v) {
    sort(v.begin(), v.end());
    priority_queue<int, vector<int>, greater<>> pq;
    for(auto [l, r] : v) {
        if(!pq.empty() && pq.top() < l) pq.pop(); // 沿用這間
        pq.push(r);
    }
    return pq.size();
}
// 3. 用最少區間蓋滿 [s, t] (實數線段): 每次在 l <= cur 的區間中
// 選 r 最大的. 蓋不滿回傳 -1
int min_cover(vector<pair<int, int>> v, int s, int t) {
    sort(v.begin(), v.end());
    int cnt = 0, cur = s, i = 0, n = v.size();
    do { // 目前 [s, cur] 已蓋好
        int best = -INF;
        while(i < n && v[i].first <= cur)
            best = max(best, v[i++].second);
        if(best < cur || (cnt && best == cur)) return -1;
        cnt++, cur = best;
    } while(cur < t);
    return cnt;
}
// 4. 交換論證排序: 只比較相鄰兩個 a, b 誰放前面比較好
// 例: 工作時間 t, 權重 w, 最小化 sum w * 完成時間
// a 在前較好 <=> a.t * b.w < b.t * a.w (注意溢位, 不要用除法)
// 5. 反悔貪心: 每個工作花 1 單位時間, 在截止 d 前完成可得 p
// 依 d 排序, 先全收, 超過時間就丟掉目前最小的 p. O(n log n)
int deadline_jobs(vector<pair<int, int>> v) { // {d, p}
    sort(v.begin(), v.end());
    priority_queue<int, vector<int>, greater<>> pq;
    int sum = 0;
    for(auto [d, p] : v) {
        pq.push(p), sum += p;
        if((int)pq.size() > d) sum -= pq.top(), pq.pop();
    }
    return sum;
}
// 6. Huffman: 每次合併最小的兩堆, 花費為兩堆和, 求最小總花費
int huffman(const vector<int> &a) {
    priority_queue<int, vector<int>, greater<>>
        pq(a.begin(), a.end());
    int cost = 0;
    while(pq.size() > 1) {
        int x = pq.top(); pq.pop();
        int y = pq.top(); pq.pop();
        cost += x + y, pq.push(x + y);
    }
    return cost;
}
