#include <iostream>
#include <vector>
#include <cmath>

using namespace std;
using ll = long long;

struct sparce_stable {
    int n;
    vector<vector<int>> ss;
    vector <pair <int, int>> mas;

    sparce_stable() {}

    void create(vector <pair <int, int>>&mas1) {
        mas = mas1;
        n = (int) mas.size();
        int pow_n = 0;
        int val = 1;
        while (val <= n) {
            pow_n++;
            val = (val << 1);
        }
        ss.resize(n, vector<int>(pow_n+1));
        for (int i = 0; i < n; ++i) {
            ss[i][0] = i;
        }
        for (int j = 1; j <= pow_n; ++j) {
            for (int i = 0; i <= n-(1ll << j); ++i) {
                if (mas[ss[i][j-1]].first < mas[ss[i+(1ll << (j-1))][j-1]].first) {
                    ss[i][j] = ss[i][j-1];
                } else {
                    ss[i][j] = ss[i+(1ll << (j-1))][j-1];
                }
            }
        }
    }

    ll get(int l, int r) {
        int st = __lg(r-l+1);
        if (mas[ss[l][st]].first < mas[ss[r-(1ll << st)+1][st]].first) {
            return mas[ss[l][st]].second;
        }
        return mas[ss[r-(1ll << st)+1][st]].second;
    }
};

struct graph {
    int n;
    vector <vector <int>> g;
    vector <pair <int, int>> mas;
    vector <int> tin, tout;
    sparce_stable ss;
    int sch = 0;

    graph(int n1) {
        n = n1;
        g.assign(n, vector <int>());
        tin.assign(n, 0);
        tout.assign(n, 0);
    }

    void add(int a, int b) {
        g[a].push_back(b);
        g[b].push_back(a);
    }

    void dfs(int a, int p, int dth) {
        mas.push_back({dth, a});
        tin[a] = sch++;
        for (auto b : g[a]) {
            if (b != p) {
                dfs(b, a, dth+1);
                mas.push_back({dth, a});
                sch++;
            }
        }
        tout[a] = sch++;
        mas.push_back({dth, a});
    }

    void create() {
        dfs(0, 0, 0);
        ss.create(mas);
    }

    int lca(int a, int b) {
        return ss.get(min(tin[a], tin[b]), max(tout[a], tout[b]));
    }
};

int main() {}