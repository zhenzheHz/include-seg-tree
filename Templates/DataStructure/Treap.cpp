// 需要 Random 的 rng
struct node {
    node *l = 0, *r = 0;
    int v, p = rng(), s = 1; // 值, priority, size
    bool t = 0; // 翻轉 tag
    node(int v) : v(v) {}
    void pull() { s = 1 + (l ? l->s : 0) + (r ? r->s : 0); }
    void push() {
        if(!t) return;
        swap(l, r), t = 0;
        if(l) l->t ^= 1;
        if(r) r->t ^= 1;
    }
};
int sz(node *o) { return o ? o->s : 0; }
node *merge(node *a, node *b) {
    if(!a || !b) return a ? a : b;
    if(a->p < b->p) {
        a->push(), a->r = merge(a->r, b), a->pull();
        return a;
    }
    b->push(), b->l = merge(a, b->l), b->pull();
    return b;
}
// 依值切: a < k, b >= k
void split(node *o, node *&a, node *&b, int k) {
    if(!o) return a = b = 0, void();
    o->push();
    if(o->v < k) a = o, split(o->r, a->r, b, k);
    else b = o, split(o->l, a, b->l, k);
    o->pull();
}
// 依大小切: a 為前 k 個
void ssplit(node *o, node *&a, node *&b, int k) {
    if(!o) return a = b = 0, void();
    o->push();
    if(sz(o->l) < k)
        a = o, ssplit(o->r, a->r, b, k - sz(o->l) - 1);
    else b = o, ssplit(o->l, a, b->l, k);
    o->pull();
}
void insert(node *&o, int k) {
    node *a, *b;
    split(o, a, b, k), o = merge(a, merge(new node(k), b));
}
void reverse(node *&o, int l, int r) { // 翻轉第 l~r 個
    node *a, *b, *c;
    ssplit(o, a, b, l - 1), ssplit(b, b, c, r - l + 1);
    b->t ^= 1, o = merge(a, merge(b, c));
}
// node *root = 0; for(...) root = merge(root, new node(x));
