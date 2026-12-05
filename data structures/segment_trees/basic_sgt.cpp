#include <iostream>
#include <vector>

using namespace std;
using ll = long long;

struct sgt {
    int n;
    vector<ll> sg;

    void update(int a) {
        sg[a] = sg[2*a+1]+sg[2*a+2];
    }

    void build(int a, int l, int r, vector<ll>& mas) {
        if (l == r) {
            sg[a] = mas[l];
            return;
        }
        int m = (l+r)/2;
        build(2*a+1, l, m, mas);
        build(2*a+2, m+1, r, mas);
        update(a);
    }

    sgt(vector<ll>& mas) {
        n = (int) mas.size();
        sg.assign(4*n+1000, 0);
        build(0, 0, n-1, mas);
    }

    void change(int a, int l, int r, int pos, ll val) {
        if (l > pos || r < pos) return;
        if (l == r) {
            sg[a] = val;
            return;
        }
        int m = (l+r)/2;
        change(2*a+1, l, m, pos, val);
        change(2*a+2, m+1, r, pos, val);
        update(a);
    }

    ll get(int a, int l, int r, int li, int ri) {
        if (l > ri || r < li) return 0;
        if (li <= l && r <= ri) return sg[a];
        int m = (l+r)/2;
        return get(2*a+1, l, m, li, ri)+get(2*a+2, m+1, r, li, ri);
    }

    void change(int pos, ll val) {
        change(0, 0, n-1, pos, val);
    }

    ll get(int l, int r) {
        return get(0, 0, n-1, l, r);
    }
};

int main() {}