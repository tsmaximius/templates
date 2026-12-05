#include <iostream>
#include <vector>

using namespace std;
using ll = long long;

struct pref_sum {
    int n;
    vector <ll> ps;

    pref_sum(vector <ll>& mas) {
        n = (int) mas.size();
        ps.resize(n+1);
        for (int i = 0; i < n; ++i) {
            ps[i+1] = ps[i]+mas[i];
        }
    }

    ll get(int l, int r) {
        return ps[r+1]-ps[l];
    }
};

int main() {}