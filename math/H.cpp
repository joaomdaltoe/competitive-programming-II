#include <bits/stdc++.h>
using namespace std;

#define int long long

using pii = pair<int, int>;
using vi = vector<int>;

const int INF = 4e18;
const int MOD = 1e9 + 7;
vector<pii> twins;

void build_twins(int n) {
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

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    vector<int> inputs;
    while(cin>>n) {
        inputs.push_back(n);  
    }

    build_twins(20000000);

    for (int in : inputs) {
        cout << "("<< twins[in-1].first<<", "<<twins[in-1].second << ")\n";
    }
    return 0;
}