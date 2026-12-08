#include <vector>

template <typename T>
struct Fenwick {
    int n;
    std::vector<T> tree;

    Fenwick(int n_) : n(n_) {
        tree.assign(n + 1, T());
    }

    T get(int r) const {
        T res = T();
        for (int i = r; i > 0; i = i & (i - 1)) {
            res += tree[i];
        }
        return res;
    }

    void add(int pos, const T& val) {
        ++pos;
        for (; pos <= n; pos = pos + (pos & ((~pos) + 1))) {
            tree[pos] += val;
        }
    }

    T get(int l, int r) const {
        return get(r) - get(l);
    }
};
