#include <vector>
#include <utility>

struct DSU {
    int n;
    std::vector<int> par, sz;

    DSU(int n_) : n(n_) {
        par.assign(n, -1);
        sz.assign(n, 1);
        for (int i = 0; i < n; ++i) {
            par[i] = i;
        }
    }

    int get_root(int v) {
        if (par[v] == v) {
            return v;
        }
        return par[v] = get_root(par[v]);
    }

    void unite(int v, int u) {
        v = get_root(v);
        u = get_root(u);
        if (v == u) {
            return;
        }
        if (sz[v] < sz[u]) {
            std::swap(v, u);
        }
        par[u] = v;
        sz[v] += sz[u];
    }
};
