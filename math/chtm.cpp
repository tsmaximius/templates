#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <stack>

using namespace std;
using ll = long long;

ll gcd(ll a, ll b, ll & x, ll & y) {
    if (a == 0) {
        x = 0; y = 1;
        return b;
    }
    ll x1, y1;
    ll d = gcd(b%a, a, x1, y1);
    x = y1 - (b/a)*x1;
    y = x1;
    return d;
}

int main() {
    ll a, b, n, m;
    cin >> a >> b >> n >> m;
    ll x0, y0;
    ll g = gcd(n, m, x0, y0);
    x0 *= 1/g;
    y0 *= 1/g;
    ll ans = (a*m*y0 + b*n*x0)%(n*m);
    if (ans < 0) ans += n*m;
    cout << ans << '\n';
    return 0;
}

//solve the system: x = a(mod n) and x = b (mod m)