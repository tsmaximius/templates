#include <iostream>
#include <vector>
#include <cmath>
#include <complex>

using namespace std;
using ll = long long;
using cd = complex<double>;
double pi = acos(-1);

void fft(vector<cd> &mas, bool inv) {
    int n = (int) mas.size();
    if (n == 1) return;
    vector <cd> even(n/2), odd(n/2);
    for (int i = 0; i < n/2; ++i) {
        even[i] = mas[2*i];
        odd[i] = mas[2*i+1];
    }
    fft(even, inv);
    fft(odd, inv);
    double ang = 2*pi/n;
    if (inv) ang *= -1;
    cd w(1);
    cd wn(cos(ang), sin(ang));

    for (int i = 0; i < n/2; ++i) {
        mas[i] = even[i]+w*odd[i];
        mas[i+n/2] = even[i]-w*odd[i];
        if (inv) {
            mas[i] /= 2;
            mas[i+n/2] /= 2;
        }
        w *= wn;
    }
}

vector<ll> operator*(vector<ll> a, vector<ll> b) {
    ll n1 = a.size()+b.size();
    ll n = 1;
    while (n < n1) n = (n << 1);
    vector<cd> fa(n), fb(n);
    for (int i = 0; i < (int)a.size(); ++i) fa[i] = a[i];
    for (int i = 0; i < (int)b.size(); ++i) fb[i] = b[i];
    fft(fa, 0);
    fft(fb, 0);
    for (int i = 0; i < n; ++i) {
        fa[i]*= fb[i];
    }
    fft(fa, 1);
    vector<ll> c(n1);
    for (int i = 0; i < n1; ++i) {
        c[i] = llround(fa[i].real());
    }
    return c;
}

int main() {}