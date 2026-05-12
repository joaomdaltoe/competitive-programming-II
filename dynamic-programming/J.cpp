#include <bits/stdc++.h>
using namespace std;

#define int long long

int n;

vector<vector<int>> gosta;
vector<int>dp;

int solve(int mask) {
    if (mask == (1LL << n) - 1) return 1;

    if (dp[mask] != -1) return dp[mask];

    int aluno = __builtin_popcountll(mask); // conta digs 1 em num

    long long ans = 0;

    for (int topico = 0; topico < n; topico++) {
        if (!(mask & (1LL << topico)) && gosta[aluno][topico] == 1) {
            ans += solve(mask | (1LL << topico));
        }
    }

    return dp[mask] = ans;
}

int32_t main() {
    int T;
    cin >> T;

    while (T--) {
        cin >> n;

        gosta.assign(n, vector<int>(n));

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cin >> gosta[i][j];
            }
        }

        dp.assign(1LL << n, -1);

        cout << solve(0) << "\n";
    }

    return 0;
}