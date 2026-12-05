#include <iostream>
#include <vector>

using namespace std;
using ll = long long;

struct sgt {
    int n;
    vector<ll> sg;
    vector<pair<int, int>> sn;
    vector<int> roots;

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
        check(a);
        sg[a] = sg[sn[a].first]+sg[sn[a].second];
    }

    void build(int a, int l, int r, vector<ll>& mas) {
        if (l == r) {
            sg[a] = mas[l];
            return;
        }
        int m = (l+r)/2;
        check(a);
        build(sn[a].first, l, m, mas);
        build(sn[a].second, m + 1, r, mas);
        update(a);
    }

    sgt(vector<ll>& mas) {
        n = mas.size();
        sg.push_back(0);
        sn.push_back({-1, -1});
        roots.push_back(0);
        build(0, 0, n-1, mas);
    }

    void change(int a, int a1, int l, int r, int pos, ll val) {
        if (l > pos || r < pos) return;
        if (l == r) {
            sg[a] = val;
            return;
        }
        int m = (l+r)/2;
        if (pos <= m) {
            sn[a].first = sg.size();
            sn[a].second = sn[a1].second;
            sg.push_back(0);
            sn.push_back({-1, -1});
            change(sn[a].first, sn[a1].first, l, m, pos, val);
        } else {
            sn[a].second = sg.size();
            sn[a].first = sn[a1].first;
            sg.push_back(0);
            sn.push_back({-1, -1});
            change(sn[a].second, sn[a1].second, m+1, r, pos, val);
        }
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
        int a = roots.back();
        roots.push_back(sg.size());
        sg.push_back(0);
        sn.push_back({-1, -1});
        change(roots.back(), a, 0, n-1, pos, val);
    }

    ll get(int ver, int l, int r) {
        return get(roots[ver], 0, n-1, l, r);
    }
};

int main() {}