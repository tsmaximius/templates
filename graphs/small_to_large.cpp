#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>

using namespace std;
using ll = long long;

struct graph {
    int n;
    vector <vector <int>> g;
    vector <unordered_map <int, int>> dist;
    vector <int> cur;
    vector <int> sz;
    vector <int> ms;
    vector <int> sdv;

    graph(int n1) {
        n = n1;
        g.assign(n, vector <int>());
        dist.assign(n, unordered_map <int, int>());
        cur.assign(n, 0);
        ms.assign(n, -1);
        sdv.assign(n, 0);
        sz.assign(n, 0);
        for (int i = 0; i < n; ++i) {
            cur[i] = i;
        }
    }

    void add(int a, int b) {
        g[a].push_back(b);
        g[b].push_back(a);
    }

    void dfs0(int a, int p) {
        sz[a] = 1;
        for (auto b : g[a]) {
            if (b != p) {
                dfs0(b, a);
                sz[a] += sz[b];
                if (ms[a] == -1 || sz[ms[a]] < sz[b]) {
                    ms[a] = b;
                }
            }
        }
    }

    void dfs1(int a, int p) {
        if (ms[a] != -1) {
            dfs1(ms[a], a);
            cur[a] = cur[ms[a]];
            sdv[a] = sdv[ms[a]]+1;
        }

        dist[cur[a]][-sdv[a]]++;
        for (auto b : g[a]) {
            if (b != ms[a] && b != p) {
                dfs1(b, a);
                for (auto [d, cnt] : dist[cur[b]]) {
                    dist[cur[a]][d+sdv[b]-sdv[a]+1] += cnt;
                }
            }
        }
    }
};

int main() {}