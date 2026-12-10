#include <iostream>
#include <vector>
#include <map>

using namespace std;

int main() {
    string s;
    cin >> s;
    int n = (int)s.size(), cnt0 = 1, c = 1;
    s += '#';
    vector<int> rev(n + 1), suf(n + 1);
    vector<vector<int>> cntsort(26);
    rev[n] = 0;
    suf[0] = n;
    for (int i = 0; i < n; ++i) {
        cntsort[s[i] - 'a'].push_back(i);
    }
    for (vector<int> x : cntsort) {
        for (int u : x) {
            rev[u] = c;
            suf[cnt0++] = u;
        }
        if (x.size() > 0)
            c++;
    }
    for (int i = 0; i < n; ++i) {
        s += s[i];
        rev.push_back(rev[i]);
    }
    vector<int> suf2(n + 1), rev2(n + 1), cnt(n + 1);
    for (int l = 2; l < 2 * n; l *= 2) {
        suf2.assign(n + 1, 0);
        rev2.assign(n + 1, 0);
        cnt.assign(n + 1, 0);
        for (int i = 0; i <= n; ++i) {
            suf2[i] = (suf[i] - l / 2) % (n + 1);
            if (suf2[i] < 0)
                suf2[i] += n + 1;
            cnt[rev[i]]++;
        }
        for (int i = 1; i <= n; ++i) {
            cnt[i] += cnt[i - 1];
        }
        for (int i = n; i >= 0; --i) {
            suf[--cnt[rev[suf2[i]]]] = suf2[i];
        }
        int cur = 0;
        pair<int, int> prev = {rev[suf[0]], rev[(suf[0] + l / 2) % (n + 1)]};
        for (int i = 0; i <= n; ++i) {
            pair<int, int> p = {rev[suf[i]], rev[(suf[i] + l / 2) % (n + 1)]};
            if (p != prev)
                cur++;
            rev2[suf[i]] = cur;
            prev = {rev[suf[i]], rev[(suf[i] + l / 2) % (n + 1)]};
        }
        rev2.swap(rev);
    }
    for (int i = 1; i <= n; ++i)
        cout << suf[i] + 1 << '\n';
}