#include <cstdint>
#include <utility>
#include <random>

template <typename T>
struct Treap {
    struct Node {
        T x;
        uint64_t y;
        int sz = 1;
        Node* l = nullptr;
        Node* r = nullptr;

        Node(const T& x_, uint64_t y_) : x(x_), y(y_) {}
    };

    std::mt19937_64 rnd{57};

    Node* root = nullptr;

    int size(Node* v) {
        if (v == nullptr) {
            return 0;
        }
        return v->sz;
    }

    void pull(Node* v) {
        if (v == nullptr) {
            return;
        }
        v->sz = 1 + size(v->l) + size(v->r);
    }

    Node* merge(Node* v1, Node* v2) {
        if (v1 == nullptr) {
            return v2;
        }
        if (v2 == nullptr) {
            return v1;
        }
        if (v1->y > v2->y) {
            v1->r = merge(v1->r, v2);
            pull(v1);
            return v1;
        }
        v2->l = merge(v1, v2->l);
        pull(v2);
        return v2;
    }

    std::pair<Node*, Node*> split(Node* v, T x) {
        if (v == nullptr) {
            return {nullptr, nullptr};
        }
        if (v->x >= x) {
            auto [v1, v2] = split(v->l, x);
            v->l = v2;
            pull(v);
            return {v1, v};
        }
        auto [v1, v2] = split(v->r, x);
        v->r = v1;
        pull(v);
        return {v, v2};
    }

    void insert(T x) {
        auto [v1, v2] = split(root, x);
        Node* vx = new Node(x, rnd());
        root = merge(v1, merge(vx, v2));
    }

    Node* erase_one(Node* v, T x) {
        if (v == nullptr) {
            return nullptr;
        }
        if (v->x == x && v->l == nullptr) {
            Node* next = v->r;
            delete v;
            return next;
        }
        if (v->x >= x) {
            v->l = erase_one(v->l, x);
        } else {
            v->r = erase_one(v->r, x);
        }
        pull(v);
        return v;
    }

    void erase(T x) {
        auto [v1, v2] = split(root, x);
        v2 = erase_one(v2, x);
        root = merge(v1, v2);
    }
};
