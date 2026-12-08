// 下面兩行 include 要放在 #define int int64_t 之前!
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template<class T>
using ordered_set = tree<T, null_type, less<T>,
    rb_tree_tag, tree_order_statistics_node_update>;
// multiset: less_equal<T> (erase 要用 find_by_order)
// map: null_type 換成 value 型別
// find_by_order(k): 第 k 小 (0-based) 的 iterator
// order_of_key(x): 小於 x 的個數
