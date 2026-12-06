#include <iostream>
#include <vector>
#include <cmath>

using namespace std;
using ll = long long;

struct sparce_stable {
    int n;
    vector<vector<ll>> ss;

    sparce_stable(vector<ll>&mas) {
        n = (int) mas.size();
        int pow_n = 0;
        ll val = 1;
        while (val <= n) {
            pow_n++;
            val = (val << 1);
        }
        ss.resize(n, vector<ll>(pow_n+1));
        for (int i = 0; i < n; ++i) {
            ss[i][0] = mas[i];
        }
        for (int j = 1; j <= pow_n; ++j) {
            for (int i = 0; i <= n-(1ll << j); ++i) {
                ss[i][j] = min(ss[i][j-1], ss[i+(1ll << (j-1))][j-1]);
            }
        }
    }

    ll get(int l, int r) {
        int st = __lg(r-l+1);
        return min(ss[l][st], ss[r-(1ll << st)+1][st]);
    }
};

int main() {}