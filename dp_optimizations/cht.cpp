#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;
using ll = long long;
using dbl = long double;

struct line {
    ll k, b;

    ll val(ll x) {return k*x+b;}

    dbl intersection(line l) {
        return (l.b-b)/static_cast<dbl>(k-l.k);
    }
};

struct cht {
    vector <line> ls;
    vector <dbl> x;

    void add(line l) {
        if (!ls.empty() && ls.back().k == l.k) {
            if (l.b >= ls.back().b) return;
            ls.pop_back();
            x.pop_back();
        }
        while (!ls.empty()) {
            dbl x1 = ls.back().intersection(l);
            if (x1 <= x.back()) {
                x.pop_back();
                ls.pop_back();
            } else {
                break;
            }
        }
        if (ls.empty()) {
            x.push_back(-2e9);
            ls.push_back(l);
        } else {
            x.push_back(ls.back().intersection(l));
            ls.push_back(l);
        }
    }

    ll get(ll x1) {
        auto it = upper_bound(x.begin(), x.end(), x1);
        int i = it-x.begin()-1;
        return ls[i].val(x1);
    }
};

int main() {}