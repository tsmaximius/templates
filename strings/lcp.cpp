#include <iostream>
#include <vector>
#include <map>

using namespace std;
using ll = long long;

int main() {
    string s;
    cin >> s;
    int n = (int)s.size();
    int cnt = 1, c = 1;
    s += '#';
    vector<int> rev(n + 1), suffmass(n + 1);
    vector<vector<int>> cntsort(26);
    rev[n] = 0;
    suffmass[0] = n;
    for (int i = 0; i < n; ++i) {
        cntsort[s[i] - 'a'].push_back(i);
    }
    for (vector<int> x : cntsort) {
        for (int u : x) {
            rev[u] = c;
            suffmass[cnt++] = u;
        }
        if (x.size() > 0)
            c++;
    }
    for (int i = 0; i < n; ++i) {
        s += s[i];
        rev.push_back(rev[i]);
    }
    for (int l = 2; c < n + 1; l *= 2) {
        vector<pair<pair<int, int>, int>> v(n + 1);
        vector<vector<pair<int, int>>> csort(c);
        for (int i = 0; i <= n; ++i) {
            v[i] = {{rev[i], rev[i + l / 2]}, i};
            csort[rev[i + l / 2]].push_back({rev[i], i});
        }
        v = {};
        for (int i = 0; i < c; ++i) {
            for (auto [x, y] : csort[i]) {
                v.push_back({{ x, i }, y});
            }
        }
        csort.assign(n + 1, {});
        for (int i = 0; i <= n; ++i) {
            csort[v[i].first.first].push_back({v[i].first.second, v[i].second});
        }
        v = {};
        for (int i = 0; i < c; ++i) {
            for (auto [x, y] : csort[i]) {
                v.push_back({{i, x}, y});
            }
        }
        c = 0;
        for (int i = 0; i <= n; ++i) {
            suffmass[i] = v[i].second;
            if (i > 0 && v[i].first == v[i - 1].first)
                rev[v[i].second] = rev[v[i - 1].second];
            else
                rev[v[i].second] = c++;
        }
    }
    vector<int> lcp(n + 1);
    int l = 0;
    for (int i = 0; i < n; ++i) {
        if (rev[i] - 1 <= 0)
            continue;
        for (int u = l; u < n; ++u) {
            if (s[suffmass[rev[i] - 1] + u] != s[suffmass[rev[i]] + u])
                break;
            l++;
        }
        lcp[rev[i]] = l;
        l--;
        if (l < 0)
            l = 0;
    }
    int c0 = n;
    ll answ = 0;
    for (int i = 2; i <= n; ++i) {
        answ += c0 - lcp[i];
        c0--;
    }
    cout << answ + 1;
}