#include <bits/stdc++.h>
using namespace std;

// É o problema da distância de edição. 
// O custo de cada operação é 1. Use scanf(“%[^\n]%*c”, s1)
// na entrada, mas pode ser que não precise 
// (apenas para garantir)
// colunas caract s1 e linhas carac s2, vazio em 0,0

int main() {
    int T;
    cin >> T;
    while (T--) {
        string s1, s2;
        cin >> s1 >> s2;
        int a = s1.size(), b = s2.size();

        vector<vector<int>> dp(a + 1, vector<int>(b + 1));

        for (size_t i=0; i <= a;i++) {
            dp[i][0] = i;
        }

        for (size_t i=0; i <= b;i++) {
            dp[0][i] = i;
        }

        for (size_t i=1; i<=a;i++) {
            for (size_t j=1; j<=b;j++) {
                if (s1[i-1] == s2[j-1]) dp[i][j] = dp[i-1][j-1];
                else {
                    dp[i][j] = min(
                    dp[i-1][j] + 1,     // 1
                    dp[i][j-1] + 1     // 2
                    );
                    dp[i][j] = min(
                        dp[i][j],
                        dp[i-1][j-1] + 1    // 3
                    );
                }
            }
        }
        cout << dp[a][b]<<endl;
    }
    return 0;
}