#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;
using ll = long long;

struct node {
    ll sum;
    ll maxim, minim;
    ll fl;

    node() {
        sum = 0;
        maxim = 0;
        minim = 0;
        fl = -1;
    }
};

class stb {
 private:
    ll n;
    vector <node> sg;
    
    void update(int a) {
        sg[a].sum = sg[2*a+1].sum+sg[2*a+2].sum;
        sg[a].maxim = max(sg[2*a+1].maxim, sg[2*a+2].maxim);
        sg[a].minim = min(sg[2*a+1].minim, sg[2*a+2].minim);
    }

    void push(int a, int l, int r) {
        if (sg[a].fl != -1) {
            int m = (l+r)/2;
            sg[2*a+1].maxim = sg[a].fl;
            sg[2*a+1].minim = sg[a].fl;
            sg[2*a+2].maxim = sg[a].fl;
            sg[2*a+2].minim = sg[a].fl;
            sg[2*a+1].sum = sg[a].fl*(m-l+1);
            sg[2*a+2].sum = sg[a].fl*(r-m);
            sg[2*a+1].fl = sg[a].fl;
            sg[2*a+2].fl = sg[a].fl;
            sg[a].fl = -1;
        }
    }
    void build(int a, int l, int r, vector <ll> &mas) {
        if (l == r) {
            sg[a].sum = mas[l];
            sg[a].maxim = mas[l];
            sg[a].minim = mas[r];
            return;
        }
        int m = (l+r)/2;
        build(a*2+1, l, m, mas);
        build(a*2+2, m+1, r, mas);
        update(a);
    }

    ll get(int a, int l, int r, int li, int ri) {
        if (l > ri || r < li) {
            return 0;
        }
        if (li <= l && r <= ri) {
            return sg[a].sum;
        }
        int m = (l+r)/2;
        push(a, l, r);
        return get(2*a+1, l, m, li, ri)+get(2*a+2, m+1, r, li, ri);
    }

    void set1(int a, int l, int r, int pos, ll val) {
        if (l > pos || r < pos) return;
        if (l == r) {
            sg[a].sum = val;
            sg[a].minim = val;
            sg[a].maxim = val;
            return;
        }
        int m = (l+r)/2;
        push(a, l, r);
        set1(2*a+1, l, m, pos, val);
        set1(2*a+2, m+1, r, pos, val);
        update(a);
    }

    void set2(int a, int l, int r, int li, int ri, ll mod) {
        if (l > ri || r < li || sg[a].maxim < mod) return;
        if (li <= l && r <= ri && sg[a].maxim == sg[a].minim) {
            sg[a].sum = (sg[a].maxim%mod)*(r-l+1);
            sg[a].maxim = sg[a].maxim%mod;
            sg[a].minim = sg[a].minim%mod;
            sg[a].fl = sg[a].maxim;
            return;
        }
        int m = (l+r)/2;
        push(a, l, r);
        set2(a*2+1, l, m, li, ri, mod);
        set2(a*2+2, m+1, r, li, ri, mod);
        update(a);
    }

 public:
    
    stb(vector <ll> &mas) {
        n = (ll) mas.size();
        sg.resize(4*n+1000);
        build(0, 0, n-1, mas);
    }

    ll sum(int l, int r) {
        return get(0, 0, n-1, l, r);
    }

    void set_val(int pos, ll val) {
        set1(0, 0, n-1, pos, val);
    }

    void set_mod(int l, int r, ll mod) {
        set2(0, 0, n-1, l, r, mod);
    }
};

int main() {}