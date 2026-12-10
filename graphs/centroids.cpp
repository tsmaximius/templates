#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <queue>

using namespace std;
using ll = long long;

struct node {
    int a, p, n1;
};

struct graph {
    int n;
    vector <vector <int>> g;
    vector <int> pr;
    vector <int> sz;
    vector <int> used;
    vector <int> bp;
    vector <int> tin, tout;
    vector <int> dth;
    int sch = 1;

    graph(int n1) {
        n = n1;
        g.assign(n, vector <int>());
        pr.assign(n, -1);
        sz.assign(n, 0);
        used.assign(n, 0);
        bp.assign(20*n, 0);
        tin.assign(n, 0);
        tout.assign(n, 0);
        dth.assign(n, 0);
    }

    void add(int a, int b) {
        g[a].push_back(b);
        g[b].push_back(a);
    }

    int cent(int a, int p, int n1) {
        for (auto b : g[a]) {
            if (used[b] == 0 && p != b && sz[b] > n1/2) {
                return cent(b, a, n1);
            }
        }
        return a;
    }

    void dfs_build(int a, int p) {
        bp[20*a] = p;
        tin[a] = sch++;
        for (auto b : g[a]) {
            if (b != p) {
                dth[b] = dth[a]+1;
                dfs_build(b, a);
            }
        }
        tout[a] = sch++;
    }

    int lca(int a, int b) {
        if (a == b) return a;
        if (dth[a] < dth[b]) swap(a, b);
        for (int i = 19; i >= 0; --i) {
            if (!(tin[bp[20*a+i]] <= tin[b] && tout[b] <= tout[bp[20*a+i]])) {
                a = bp[20*a+i];
            }
        }
        return bp[20*a];
    }

    int dist(int a, int b) {
        int c = lca(a, b);
        return dth[a]+dth[b]-dth[c]*2;
    }

    void dfs_sz(int a, int p) {
        sz[a] = 1;
        for (auto b : g[a]) {
            if (b != p && used[b] == 0) {
                dfs_sz(b, a);
                sz[a] += sz[b];
            }
        }
    }

    void create() {
        dfs_build(0, 0);
        for (int i = 1; i < 20; ++i) {
            for (int j = 0; j < n; ++j) {
                bp[20*j+i] = bp[bp[20*j+i-1]*20+i-1];
            }
        }

        queue<node> st;
        st.push({0, -1, n});
        while(!st.empty()) {
            auto v = st.front();
            int a = v.a, p = v.p, n1 = v.n1;
            st.pop();
            dfs_sz(a, a);
            int cur_cent = cent(a, a, n1);
            pr[cur_cent] = p;
            used[cur_cent] = 1;
            dfs_sz(cur_cent, cur_cent);
            for (auto b : g[cur_cent]) {
                if (used[b] == 0) {
                    st.push({b, cur_cent, sz[b]});
                }
            }
        }
    }
};

int main() {}