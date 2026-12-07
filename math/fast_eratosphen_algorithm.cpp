#include <iostream>
#include <string.h>
#include <vector>

using namespace std;
using ll = long long;

bool used[100000001];
vector <ll> primes;

void build() {
    memset(used, sizeof(used), false);
    used[0] = true;
    used[1] = true;
    for (int i = 2; i <= 1e8; ++i) {
        if (!used[i]) {
            primes.push_back(i);
        }
        for (auto a : primes) {
            if (1ll*i*a > 1e8) break;
            used[i*a] = true;
            if (i%a == 0) break;
        }
    }
}

int main() {}