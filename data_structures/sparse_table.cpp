#include <cstdint>
#include <bit>
#include <vector>

template <typename T, typename F>
struct SparseTable {
    int n;
    std::vector<std::vector<T>> arr;
    F func;

    SparseTable(const std::vector<T>& a, F f) : n((int)a.size()), func(f) {
        if (n == 0) {
            return;
        }
        int sz = std::bit_width((uint64_t)n);
        arr.assign(sz, std::vector<T>(n));
        arr[0] = a;
        for (int i = 1; i < sz; ++i) {
            for (int j = 0; j + (1ll << i) <= n; ++j) {
                arr[i][j] = func(arr[i - 1][j], arr[i - 1][j + (1ll << (i - 1))]);
            }
        }
    }

    T get(int l, int r) const {
        int cur = std::bit_width((uint64_t)(r - l)) - 1;
        return func(arr[cur][l], arr[cur][r - (1ll << cur)]);
    }
};
