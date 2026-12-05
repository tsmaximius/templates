#include <iostream>
#include <vector>

using namespace std;
using ll = long long;

struct node {
    ll sum;
    int maxim;
    int sec_maxim;
    int cnt_maxim;
    int fl;

    node() {
        sum = 0;
        maxim = 0;
        sec_maxim = 0;
        cnt_maxim = 1;
        fl = -1;
    }
};

class stb {
 private:
    int n;
    vector <node> sg;

    void push(int a) {
        if (sg[a].fl == -1) return;
        if (sg[2*a+1].maxim > sg[a].fl) {
            sg[2*a+1].sum -= ((ll) sg[2*a+1].maxim-sg[a].fl)*sg[2*a+1].cnt_maxim;
            sg[2*a+1].maxim = sg[a].fl;
            sg[2*a+1].fl = sg[a].fl;
        }
        if (sg[2*a+2].maxim > sg[a].fl) {
            sg[2*a+2].sum -= ((ll) sg[2*a+2].maxim-sg[a].fl)*sg[2*a+2].cnt_maxim;
            sg[2*a+2].maxim = sg[a].fl;
            sg[2*a+2].fl = sg[a].fl;
        }
        sg[a].fl = -1;
    }

    void update(int a) {
        push(a);
        sg[a].sum = sg[2*a+1].sum+sg[2*a+2].sum;
        if (sg[2*a+1].maxim > sg[2*a+2].maxim) {
            sg[a].maxim = sg[2*a+1].maxim;
            sg[a].cnt_maxim = sg[2*a+1].cnt_maxim;
            if (sg[2*a+2].maxim > sg[2*a+1].sec_maxim) {
                sg[a].sec_maxim = sg[2*a+2].maxim;
            } else {
                sg[a].sec_maxim = sg[2*a+1].sec_maxim;
            }
        } else if (sg[2*a+1].maxim == sg[2*a+2].maxim) {
            sg[a].maxim = sg[2*a+1].maxim;
            sg[a].cnt_maxim = sg[2*a+1].cnt_maxim+sg[2*a+2].cnt_maxim;
            if (sg[2*a+2].sec_maxim > sg[2*a+1].sec_maxim) {
                sg[a].sec_maxim = sg[2*a+2].sec_maxim;
            } else {
                sg[a].sec_maxim = sg[2*a+1].sec_maxim;
            }
        } else {
            sg[a].maxim = sg[2*a+2].maxim;
            sg[a].cnt_maxim = sg[2*a+2].cnt_maxim;
            if (sg[2*a+1].maxim > sg[2*a+2].sec_maxim) {
                sg[a].sec_maxim = sg[2*a+1].maxim;
            } else {
                sg[a].sec_maxim = sg[2*a+2].sec_maxim;
            }
        }
    }

    void build(int a, int l, int r, vector <int> &mas) {
        if (l == r) {
            sg[a].sum = (ll) mas[l];
            sg[a].maxim = mas[l];
            return;
        }
        int m = (l+r)/2;
        build(2*a+1, l, m, mas);
        build(2*a+2, m+1, r, mas);
        update(a);
    }

    void change(int a, int l, int r, int li, int ri, int val) {
        if (l > ri || r < li || sg[a].maxim <= val) return;
        if (li <= l && r <= ri && sg[a].sec_maxim < val && sg[a].maxim > val) {
            sg[a].sum -= ((ll) sg[a].maxim-val)*sg[a].cnt_maxim;
            sg[a].maxim = val;
            sg[a].fl = val;
            return;
        }
        int m = (l+r)/2;
        push(a);
        change(2*a+1, l, m, li, ri, val);
        change(2*a+2, m+1, r, li, ri, val);
        update(a);
    }

    ll get(int a, int l, int r, int li, int ri) {
        if (l > ri || r < li) return 0;
        if (li <= l && r <= ri) return sg[a].sum;
        int m = (l+r)/2;
        push(a);
        return get(2*a+1, l, m, li, ri)+get(2*a+2, m+1, r, li, ri);
    }

 public:
    stb(vector <int> mas) {
        n = (int) mas.size();
        sg.resize(4*n+1000);
        build(0, 0, n-1, mas);
    }

    void change(int l, int r, int val) {
        change(0, 0, n-1, l, r, val);
    }

    ll get_sum(int l, int r) {
        return get(0, 0, n-1, l, r);
    }
};

int main() {}