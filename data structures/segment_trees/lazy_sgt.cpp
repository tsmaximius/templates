#include <iostream>
#include <vector>

using namespace std;
using ll = long long;

struct sgt {
    int n;
    vector<ll> sg;
    vector<ll> d;

    void push(int a) {
        if (d[a] != 0) {
            d[2*a+1] += d[a];
            d[2*a+2] += d[a];
            sg[2*a+1] += d[a];
            sg[2*a+2] += d[a];
            d[a] = 0;
        }
    }

    void update(int a) {
        push(a);
        sg[a] = max(sg[2*a+1], sg[2*a+2]);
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
        d.assign(4*n+1000, 0);
        build(0, 0, n-1, mas);
    }

    void change(int a, int l, int r, int li, int ri, ll val) {
        if (l > ri || r < li) return;
        if (li <= l && r <= ri) {
            sg[a] += val;
            d[a] += val;
            return;
        }
        int m = (l+r)/2;
        push(a);
        change(2*a+1, l, m, li, ri, val);
        change(2*a+2, m+1, r, li, ri, val);
        update(a);
    }

    ll get(int a, int l, int r, int li, int ri) {
        if (l > ri || r < li) return -2e18;
        if (li <= l && r <= ri) return sg[a];
        int m = (l+r)/2;
        push(a);
        return max(get(2*a+1, l, m, li, ri), get(2*a+2, m+1, r, li, ri));
    }

    void change(int l, int r, ll val) {
        change(0, 0, n-1, l, r, val);
    }

    ll get(int l, int r) {
        return get(0, 0, n-1, l, r);
    }
};

int main() {}