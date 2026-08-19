#include <bits/stdc++.h>
using namespace std;

#define int long long

using pii = pair<int, int>;
using vi = vector<int>;

const int INF = 4e18;
const int MOD = 1e9 + 7;

int gcdExtended(int a, int b, int &x, int &y) {

    // Base Case 
    if (a == 0)  { 
        x = 0; 
        y = 1; 
        return b; 
    } 

    int x1, y1; 
    int gcd = gcdExtended(b%a, a, x1, y1); 

    // Update x and y using results of 
    // recursive call 
    x = y1 - (b/a) * x1; 
    y = x1; 
    return gcd; 
} 

int findGCD(int a, int b) {

    int x = 1, y = 1;
    return gcdExtended(a, b, x, y);
}

int phi(int n) {
    int ans = n;

    for (int p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            while (n % p == 0) {
                n /= p;
            }

            ans = ans / p * (p - 1);
        }
    }

    if (n > 1) {
        ans = ans / n * (n - 1);
    }

    return ans;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    while(cin >> t && t!=0) {
        cout << phi(t) << endl;
    }
    return 0;
}