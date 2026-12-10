/*
this realisation solve a task where we have a tree graph and need 
set some values at a node and find a min value at a route from 
one node to other (task name mail reform; informatics id: 113706)
*/

#include <iostream>
#include <cmath>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <map>
#include <bitset>
#include <string>
#include <numeric>
#include <set>
#include <random>
#include <complex>
#include <ctime>
#include <stack>
#include <unordered_set>
#include <immintrin.h>

using namespace std;

struct sgt {
    int n;
    vector <int> sg;

    void update(int a) {
        sg[a] = max(sg[2*a+1], sg[2*a+2]);
    }

    void change(int a, int l, int r, int pos, int val) {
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

    int get_max(int a, int l, int r, int li, int ri) {
        if (l > ri || r < li) return -2e9;
        if (li <= l && r <= ri) {
            return sg[a];
        }
        int m = (l+r)/2;
        return max(get_max(2*a+1, l, m, li, ri), get_max(2*a+2, m+1, r, li, ri));
    }

    sgt() {}
    
    void create(int n1) {
        n = n1;
        sg.resize(4*n+1000);
    }

    void change(int pos, int val) {
        change(0, 0, n-1, pos, val);
    }

    int get_max(int l, int r) {
        return get_max(0, 0, n-1, l, r);
    }
};

struct graph {
    int n;
    vector <vector <int>> g;
    vector <vector <int>> g1;
    vector <int> sz;
    vector <int> pred;
    vector <int> tin, tout;
    vector <int> head;
    int sch = 0;
    sgt st;

    void dfs0(int a, int p) {
        pred[a] = p;
        for (auto b : g1[a]) {
            if (b != p) {
                g[a].push_back(b);
                dfs0(b, a);
            }
        }
    }

    void dfs_sz(int a) {
        sz[a] = 1;
        for (auto &b : g[a]) {
            dfs_sz(b);
            sz[a] += sz[b];
            if (sz[b] > sz[g[a][0]]) {
                swap(b, g[a][0]);
            }
        }
    }

    void hld(int a) {
        tin[a] = sch++;
        for (auto b : g[a]) {
            head[b] = (b == g[a][0] ? head[a] : b);
            hld(b);
        }
        tout[a] = sch;
    }

    int ancestor(int a, int b) {
        return tin[a] <= tin[b] && tin[b] < tout[a];
    }

    void up(int &a, int &b, int &ans) {
        while (!ancestor(head[a], b)) {
            ans = max(ans, st.get_max(tin[head[a]], tin[a]));
            a = pred[head[a]];
        }
    }

    graph(int n1) {
        n = n1;
        g.resize(n);
        g1.resize(n);
        sz.resize(n);
        pred.resize(n);
        tin.resize(n);
        tout.resize(n);
        head.resize(n);
        st.create(n);
    }

    void update(int a, int val) {
        st.change(tin[a], val);
    }

    void create() {
        dfs0(0, 0);
        dfs_sz(0);
        hld(0);
    }
    
    void add(int a, int b) {
        g1[a].push_back(b);
        g1[b].push_back(a);
    }

    int get_max(int a, int b) {
        int ans = -2e9;
        up(a, b, ans);
        up(b, a, ans);
        if (!ancestor(a, b)) {
            swap(a, b);
        }
        ans = max(ans, st.get_max(tin[a], tin[b]));
        return ans;
    }
};

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin >> n;
    vector <int> mas(n);
    for (int i = 0; i < n; ++i) {
        cin >> mas[i];
    }
    graph g(n);
    for (int i = 0; i < n-1; ++i) {
        int a, b;
        cin >> a >> b;
        a--; b--;
        g.add(a, b);
    }
    g.create();
    for (int i = 0; i < n; ++i) {
        g.update(i, mas[i]);
    }
    int q;
    cin >> q;
    while (q--) {
        char c;
        cin >> c;
        if (c == '?') {
            int a, b;
            cin >> a >> b;
            a--; b--;
            cout << g.get_max(a, b) << '\n';
        } else {
            int a, val;
            cin >> a >> val;
            a--;
            g.update(a, val);
        }
    }
}