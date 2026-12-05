#include <iostream>
#include <vector>

using namespace std;
using ll = long long;

//1-индексация
struct fen {
    int n;
    vector <ll> f;

    fen(int n1) {
        n = n1;
        f.assign(n+1, 0);
    }

    ll sum(int r) {
        ll res = 0;
        for (; r > 0; r -= r&(-r)) {
            res += f[r];
        }
        return res;
    }

    ll sum(int l, int r) {
        return sum(r) - sum(l-1);
    }

    void add(int ind, ll val) {
        for (; ind <= n; ind += ind&(-ind)) {
            f[ind] += val;
        }
    }
};

int main() {}