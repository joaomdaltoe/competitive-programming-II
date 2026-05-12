#include <bits/stdc++.h>
using namespace std;

using ll = long long;
// Murcia’s Skyline - Pode resolver 
// com a maior subsequência crescente
// e maior subsequência decrescente. 
// Pode computar as duas juntas. Lembrar
// que o tamanho da sequência é na 
// verdade a soma das “larguras” dos
// prédios. PS: A solução é aceita 
// com O(N^2), mas você pode resolver
// ela usando O(NlogN). Fica como 
// desafio resolver ela em O(NlogN)
// e para isso pesquise sobre o 
// longest increasing subsequence
// in O(NlogN).

int main() {

    int N; cin>>N;
    for (int tc=0; tc < N;tc++) {
        int n; cin>>n;
        vector<int> h(n), w(n), sobe(n), desce(n);
        for (int i=0;i<n;i++) {
            cin >> h[i];
        }
        for (int i=0;i<n;i++) {
            cin >> w[i];
        }
// maior soma de larguras em uma subsequência crescente
// maior soma de larguras em uma subsequência decrescente
        int maxSobe = 0;
        int maxDesce=0;
        for (int i=0; i<n;i++) {
            sobe[i] = w[i];
            desce[i] = w[i];

            for (int j=0; j< i; j++) {
                if (h[j] < h[i]) {
                    sobe[i] = max(sobe[i], sobe[j] + w[i]);
                    if (sobe[i] > maxSobe) maxSobe = sobe[i];
                }

                if (h[j] > h[i]) {
                    desce[i] = max(desce[i], desce[j] + w[i]);
                    if (desce[i] > maxDesce) maxDesce = desce[i];
                }
            }
            maxSobe = max(maxSobe, sobe[i]);
            maxDesce = max(maxDesce, desce[i]);
        }



        if (maxSobe >= maxDesce) {
            cout << "Case "<< tc+1<< ". Increasing ("<< maxSobe<<"). Decreasing ("<<maxDesce<<")." << endl;
        }
        else cout << "Case "<< tc+1<< ". Decreasing ("<< maxDesce<<"). Increasing ("<<maxSobe<<")." << endl;
    }
    return 0;
}