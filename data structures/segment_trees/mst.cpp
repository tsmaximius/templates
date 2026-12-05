#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
using ll = long long;

struct sgt {
    int n;
    vector<vector<ll>> sg;

    void update(int a) {
        int l = 0, r = 0;
        while (l < sg[2*a+1].size() && r < sg[2*a+2].size()) {
            if (sg[2*a+1][l] < sg[2*a+2][r]) {
                sg[a].push_back(sg[2*a+1][l]);
                l++;
            } else {
                sg[a].push_back(sg[2*a+2][r]);
                r++;
            }
        }
        while (l < sg[2*a+1].size()) {
            sg[a].push_back(sg[2*a+1][l]);
            l++;
        }
        while (r < sg[2*a+2].size()) {
            sg[a].push_back(sg[2*a+2][r]);
            r++;
        }
    }

    void build(int a, int l, int r, vector<ll>& mas) {
        if (l == r) {
            sg[a] = {mas[l]};
            return;
        }
        int m = (l+r)/2;
        build(2*a+1, l, m, mas);
        build(2*a+2, m+1, r, mas);
        update(a);
    }

    sgt(vector<ll>& mas) {
        n = (int) mas.size();
        sg.resize(4*n+1000);
        build(0, 0, n-1, mas);
    }

    ll get(int a, int l, int r, int li, int ri, ll val) {
        if (l > ri || r < li) return 0;
        if (li <= l && r <= ri) {
            auto it = lower_bound(sg[a].begin(), sg[a].end(), val);
            return (ll) (it-sg[a].begin());
        }
        int m = (l+r)/2;
        return get(2*a+1, l, m, li, ri, val) + get(2*a+2, m+1, r, li, ri, val);
    }

    ll get(int l, int r, ll val) {
        return get(0, 0, n-1, l, r, val);
    }
};

int main() {}