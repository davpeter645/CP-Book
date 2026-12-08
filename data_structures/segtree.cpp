#include <vector>

template <typename Node>
struct SegmentTree {
    int n;
    std::vector<Node> tree;

    SegmentTree(int n_) : n(n_) {
        tree.assign(4 * n, Node());
        if (n > 0) {
            build(0, 0, n);
        }
    }

    template <typename T>
    SegmentTree(const std::vector<T>& arr) : n((int)arr.size()) {
        tree.assign(4 * n, Node());
        if (n > 0) {
            build(0, 0, n, arr);
        }
    }

    void build(int v, int l, int r) {
        if (r - l == 1) {
            return;
        }
        int mid = (l + r) / 2;
        build(2 * v + 1, l, mid);
        build(2 * v + 2, mid, r);
        tree[v] = Node::merge(tree[2 * v + 1], tree[2 * v + 2]);
    }

    template <typename T>
    void build(int v, int l, int r, const std::vector<T>& arr) {
        if (r - l == 1) {
            tree[v].apply(l, r, arr[l]);
            return;
        }
        int mid = (l + r) / 2;
        build(2 * v + 1, l, mid, arr);
        build(2 * v + 2, mid, r, arr);
        tree[v] = Node::merge(tree[2 * v + 1], tree[2 * v + 2]);
    }

    void push(int v, int l, int r) {
        int mid = (l + r) / 2;
        tree[v].push(l, mid, r, tree[2 * v + 1], tree[2 * v + 2]);
    }

    Node get(int v, int l, int r, int ql, int qr) {
        if (ql >= r || l >= qr) {
            return Node();
        }
        if (ql <= l && r <= qr) {
            return tree[v];
        }
        push(v, l, r);
        int mid = (l + r) / 2;
        return Node::merge(get(2 * v + 1, l, mid, ql, qr), get(2 * v + 2, mid, r, ql, qr));
    }

    template <typename T>
    void update(int v, int l, int r, int ql, int qr, const T& val) {
        if (ql >= r || l >= qr) {
            return;
        }
        if (ql <= l && r <= qr) {
            tree[v].apply(l, r, val);
            return;
        }
        push(v, l, r);
        int mid = (l + r) / 2;
        update(2 * v + 1, l, mid, ql, qr, val);
        update(2 * v + 2, mid, r, ql, qr, val);
        tree[v] = Node::merge(tree[2 * v + 1], tree[2 * v + 2]);
    }

    Node get(int ql, int qr) {
        return get(0, 0, n, ql, qr);
    }

    template <typename T>
    void update(int ql, int qr, const T& val) {
        update(0, 0, n, ql, qr, val);
    }
};
