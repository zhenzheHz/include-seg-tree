mt19937_64 rng(
    chrono::steady_clock::now().time_since_epoch().count());
int rnd(int l, int r) { // [l, r]
    return uniform_int_distribution<int>(l, r)(rng);
}
// shuffle(v.begin(), v.end(), rng);
