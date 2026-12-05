#include <iostream>
#include <vector>

using namespace std;
using ll = long long;

struct sgt {
    int n;
    vector<ll> sg;
    vector<pair<int, int>> sn;

    void check(int a) {
        if (sn[a].first == -1) {
            sn[a] = {sg.size(), sg.size()+1};
            sg.push_back(0);
            sg.push_back(0);
            sn.push_back({-1, -1});
            sn.push_back({-1, -1});
        }
    }

    void update(int a) {
        sg[a] = sg[sn[a].first]+sg[sn[a].second];
    }

    sgt(int n1) {
        n = n1;
        sg.push_back(0);
        sn.push_back({-1, -1});
    }

    void change(int a, int l, int r, int pos, ll val) {
        if (l > pos || r < pos) return;
        if (l == r) {
            sg[a] = val;
            return;
        }
        int m = (l+r)/2;
        check(a);
        change(sn[a].first, l, m, pos, val);
        change(sn[a].second, m+1, r, pos, val);
        update(a);
    }

    ll get(int a, int l, int r, int li, int ri) {
        if (l > ri || r < li) return 0;
        if (li <= l && r <= ri) return sg[a];
        int m = (l+r)/2;
        check(a);
        return get(sn[a].first, l, m, li, ri)+get(sn[a].second, m+1, r, li, ri);
    }

    void change(int pos, ll val) {
        change(0, 0, n-1, pos, val);
    }

    ll get(int l, int r) {
        return get(0, 0, n-1, l, r);
    }
};

int main() {}