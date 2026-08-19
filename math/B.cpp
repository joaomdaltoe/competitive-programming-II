#include <bits/stdc++.h>
using namespace std;

#define int long long

using pii = pair<int, int>;
using vi = vector<int>;


const int INF = 4e18;
const int MOD = 1e9 + 7;
vector<int> fibonacci;

// Fibonacci: 0 1 1 2 3 5 8 13 21 ...
// mod 2:     0 1 1 0 1 1 0  1  1 ...

int fib_modulo(int n, int m) {
    int mod = 1LL << m;
    if (mod ==1) return 0;

    int volta = 3 * (1LL << (m - 1));
    n%=volta;
    fibonacci.assign(volta,0);
    fibonacci[0] = 0;
    fibonacci[1] = 1%mod;

    for (int i=2; i < volta; i++) {
        fibonacci[i] = (fibonacci[i-2] + fibonacci[i-1])%mod;
    }

    return fibonacci[n];
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m;
    while(cin>>n>>m) {
        cout << fib_modulo(n,m) << endl;
    }
    return 0;
}