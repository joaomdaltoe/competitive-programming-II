#include <bits/stdc++.h>
using namespace std;

#define int long long

using pii = pair<int, int>;
using vi = vector<int>;

const int INF = 4e18;
const int MOD = 1e9 + 7;

vector<pii> twins;
vector<int> fatores;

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

int binToDec(string s) {
    int value = 0;

    for (char bit : s) {
        value = value * 2 + (bit -'0');
    }

    return value;
}

void build_twins_of_primes(int n) {
    vector<bool> prime_vector(n+1, true);

    prime_vector[0] = false; prime_vector[1]=false;

    for (int i=2; i*i <= n; i++) {
        if (prime_vector[i]) {
            for (int j= i*i; j <=n; j+=i) prime_vector[j]=false;
        }
    }

    for (int i=2; i+2 <=n; i++) {
        if (prime_vector[i] && prime_vector[i+2]) {
            twins.push_back({i, i+2});
        }
    }
}

void fatorarNumero(int n) {
    while (n % 2 == 0) {
        fatores.push_back(2);
        n /= 2;
    }
    
    for (int i = 3; i * i <= n; i += 2) {
        while (n % i == 0) {
            fatores.push_back(i);
            n /= i;
        }
    }
    
    if (n > 2) {
        fatores.push_back(n);
    }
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

    int t = 1;
    // cin >> t;

    return 0;
}