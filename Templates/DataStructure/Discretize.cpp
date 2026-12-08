// 離散化: a 的值改成 0..k-1 (大小關係不變), 回傳原值表 v
// O(n log n). 原值 = v[a[i]]; x 的編號: lower_bound(v, x)
vector<int> discretize(vector<int> &a) {
    vector<int> v = a;
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    for(int &x : a)
        x = lower_bound(v.begin(), v.end(), x) - v.begin();
    return v;
}
