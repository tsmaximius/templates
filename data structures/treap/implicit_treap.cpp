#include <iostream>
#include <cmath>
#include <random>

using namespace std;
using ll = long long;
mt19937 mt(67);

struct treap {
    ll x, y;
    ll sz;

    treap *l = nullptr, *r = nullptr;

    treap(ll x) : x(x), y(mt()), sz(1) {}
};

ll get_sz(treap *t) {
    if (t == nullptr) return 0;
    return t->sz;
}

void update(treap *&t) {
    if (t == nullptr) return;
    t->sz = get_sz(t->l)+get_sz(t->r)+1;
}

void split(treap *t, treap *&l, treap *&r, ll sz) {
    if (t == nullptr) {
        l = nullptr;
        r = nullptr;
        return;
    }

    if (get_sz(t->l) >= sz) {
        split(t->l, l, t->l, sz);
        r = t;
        update(r);
    } else {
        split(t->r, t->r, r, sz-get_sz(t->l)-1);
        l = t;
        update(l);
    }
}

void merge(treap *&t, treap *l, treap *r) {
    if (l == nullptr) {
        t = r;
        update(t);
        return;
    }

    if (r == nullptr) {
        t = l;
        update(t);
        return;
    }

    if (l->y > r->y) {
        merge(l->r, l->r, r);
        t = l;
    } else {
        merge(r->l, l, r->l);
        t = r;
    }
    update(t);
}

int main() {}
