#include <cstdint>
#include <utility>
#include <random>

template <typename T>
struct ImplicitTreap {
    struct Node {
        T x;
        uint64_t y;
        int sz = 1;
        bool rev = false;
        Node* l = nullptr;
        Node* r = nullptr;

        Node(T x_, uint64_t y_) : x(x_), y(y_) {}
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

    void push(Node* v) {
        if (v == nullptr) {
            return;
        }
        bool rev = v->rev;
        v->rev = false;
        if (rev) {
            Node* v1 = v->l;
            if (v1 != nullptr) {
                v1->rev = (v1->rev) ^ rev;
                std::swap(v1->l, v1->r);
            }
            Node* v2 = v->r;
            if (v2 != nullptr) {
                v2->rev = (v2->rev) ^ rev;
                std::swap(v2->l, v2->r);
            }
        }
    }

    Node* merge(Node* v1, Node* v2) {
        if (v1 == nullptr) {
            return v2;
        }
        if (v2 == nullptr) {
            return v1;
        }
        push(v1);
        push(v2);
        if (v1->y > v2->y) {
            v1->r = merge(v1->r, v2);
            pull(v1);
            return v1;
        }
        v2->l = merge(v1, v2->l);
        pull(v2);
        return v2;
    }

    std::pair<Node*, Node*> split(Node* v, int sz) {
        if (v == nullptr) {
            return {nullptr, nullptr};
        }
        if (sz == 0) {
            return {nullptr, v};
        }
        push(v);
        if (size(v->l) >= sz) {
            auto [v1, v2] = split(v->l, sz);
            v->l = v2;
            pull(v);
            return {v1, v};
        }
        auto [v1, v2] = split(v->r, sz - 1 - size(v->l));
        v->r = v1;
        pull(v);
        return {v, v2};
    }

    void insert(int ind, const T& x) {
        auto [v1, v2] = split(root, ind);
        Node* vx = new Node(x, rnd());
        root = merge(v1, merge(vx, v2));
    }

    void erase(int ind) {
        auto [v1, v2] = split(root, ind);
        auto [v3, v4] = split(v2, 1);
        delete v3;
        root = merge(v1, v4);
    }

    void reverse(int l, int r) {
        auto [v1, v2] = split(root, l);
        auto [v3, v4] = split(v2, r - l);
        if (v3 != nullptr) {
            v3->rev ^= true;
            std::swap(v3->l, v3->r);
        }
        root = merge(v1, merge(v3, v4));
    }
};
