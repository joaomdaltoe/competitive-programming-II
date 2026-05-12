#include <bits/stdc++.h>
using namespace std;

// Bar Codes - Veja que como há apenas duas cores, 
// toda vez que for aumentar a quantidade de barras 
// (do menor para o maior subproblema) podes ignorar 
// qual cores são as demais. A nova barra sempre será 
// preta e “altera” todas as demais. O objetivo é criar 
// uma base e sempre ir adicionando uma nova barra.

// formas de escrever k como somas de k numeros cada k sendo <= m
using ll = long long;
int main() {
    int n, k, m;
    while(cin>>n>>k>>m) {
        vector<vector<ll>> dp(k+1, vector<ll>(n+1));
        dp[0][0]=1;

        for (int barras=1; barras <=k; barras++) {
            for (int unidades=1; unidades<=n; unidades++) {
                for (int largura=1; largura<=m; largura++) {
                    if (unidades - largura >= 0) {
                        dp[barras][unidades] += dp[barras-1][unidades-largura];
                    }
                }
            }
        }
        cout << dp[k][n]<<endl;
    }
    return 0;
}