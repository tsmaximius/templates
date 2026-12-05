#include <iostream>
#include <vector>

using namespace std;
using ll = long long;

struct dsu {
    int n;
    vector <int> pred, size;

    dsu(int n1) {
        n = n1;
        pred.assign(n, 0);
        size.assign(n, 1);
        for (int i = 0; i < n; ++i) pred[i] = i;
    }

    int find_root(int a) {return a == pred[a] ? a : pred[a] = find_root(pred[a]);}

    void merge(int a, int b) {
        a = find_root(a); b = find_root(b);
        if (a == b) return;
        if (size[a] > size[b]) swap(a, b);
        pred[a] = b;
        size[b] += size[a];
    }
};

int main() {}