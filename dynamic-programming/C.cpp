#include <bits/stdc++.h>
using namespace std;

// o que cada estado da dp significa
// casos base, o que eu já sei de posições da dp
// como transicionar entre estados para chegar onde preciso
// onde na dp estará meu resultado

using ll = long long;

int main() {

    ll a0, n;
    while (cin >> n >> a0) {
    
        vector<vector<ll>> dp(n + 1, vector<ll>(n + 1));
        dp[n][1] = a0;

        for (int i = n; i >= 1; i--) {
            for (int j = 1; j <= i; j++) {
                if (i==n && j==1) continue;

                ll first=0;

                if (i < n) {
                    for (int k = i+1;k<=n;k++) {
                        first = max(first, dp[k][1] +dp[k][j]);
                    }
                }
                ll second=0;
                if (j > 1) {
                    for (int k = 1;k<j;k++) {
                        second = max(second, dp[i][k] +dp[n][k]);
                    }
                }


                dp[i][j] = first+second;
            }
        }

        for (int len = 1; len <= n - 1; len++) {
            for (int i = 1; i + len <= n; i++) {
                int j = i + len;

                ll best = 0;

                for (int k = i; k < j; k++) {
                    best = max(best, dp[i][k] + dp[k + 1][j]);
                }

                dp[i][j] = best;
            }
        }

        cout << dp[1][n] << endl;
    }
    return 0;
}