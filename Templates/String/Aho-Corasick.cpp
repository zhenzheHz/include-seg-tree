// 字元 'a'..'z', MAXN >= 模式串總長 + 1
// id[i] = insert(p_i); build(); query(t);
// 之後 cnt[id[i]] = p_i 在 t 中出現次數
struct AC {
    int tr[MAXN][26], fail[MAXN], cnt[MAXN], idx = 0;
    vector<int> ord;
    int insert(const string &s) {
        int u = 0;
        for(char c : s) {
            if(!tr[u][c - 'a']) tr[u][c - 'a'] = ++idx;
            u = tr[u][c - 'a'];
        }
        return u;
    }
    void build() {
        queue<int> q;
        for(int c = 0; c < 26; c++)
            if(tr[0][c]) q.push(tr[0][c]);
        while(!q.empty()) {
            int u = q.front(); q.pop(); ord.push_back(u);
            for(int c = 0; c < 26; c++) {
                int &v = tr[u][c];
                if(v) fail[v] = tr[fail[u]][c], q.push(v);
                else v = tr[fail[u]][c];
            }
        }
    }
    void query(const string &t) {
        int u = 0;
        for(char c : t) u = tr[u][c - 'a'], cnt[u]++;
        for(int i = (int)ord.size() - 1; i >= 0; i--)
            cnt[fail[ord[i]]] += cnt[ord[i]];
    }
};
