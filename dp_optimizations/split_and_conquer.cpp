#include <iostream>
#include <vector>

using namespace std;
using ll = long long;
int INF = 1e9;

int cost(int l, int r) {
    //this function should fin a cost of segment of values from l to r
    
    /*
    at some tasks more usefull solution is create a k vectors 
    with current information about segment (sliding window technique).
    It will work fast because by a structure of split and conquer optimization
    we will look at any ellement a constant number of times (it's easy to proof)
    */
}

//at a begin it should be full with neutral numbers
vector <vector <int>> dp;

//current segment from l to r
//current optimal segment from l_opt to r_opt (we recalculate using an ellement from it)
//number of layer is k
void solve(int l, int r, int l_opt, int r_opt, int k) {
    if (l > r) return;
    int m = (l+r)/2;
    int opt = l_opt;
    for (int i = l_opt; i <= min(m-1, r_opt); ++i) {
        if (dp[k][m] > dp[k-1][i]+cost(i+1, m)) {
            dp[k][m] = dp[k-1][i]+cost(i+1, m);
            opt = i;
        }
    }
    if (l == r) return;
    solve(l, m-1, l_opt, opt, k);
    solve(m+1, r, opt, r_opt, k);
}

int main() {
    int n, k;
    cin >> n >> k;
    dp.assign(k, vector <int>(n, INF));

    //inicialisation of first layer
    for (int i = 0; i < n; ++i) {
        /*dp[0][i] = ...;*/
    }

    //calculate dp
    for (int i = 1; i < k; ++i) {
        solve(i, n-1, i-1, n-1, i);
    }
}