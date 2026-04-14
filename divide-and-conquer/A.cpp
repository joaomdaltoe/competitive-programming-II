#include <bits/stdc++.h>
using namespace std;

/*
Solve(C)
Se C é pequeno o suficiente, resolva diretamente
Divida C em k subproblemas de tamanho Tk
Para cada subproblema i de k
Solve(i)
Combine as soluções dos subproblemas
*/

int main() {
    int N,M;
    while (cin >> N >> M && N!=0 && M!=0) {
        vector<vector<int>> matrix(N, vector<int>(M));

        for (int i=0; i < N; i++) {
            for (int j=0; j < M; j++) {
                cin >> matrix[i][j];
            }
        }

        int Q;
        cin >> Q;

        while(Q--) {
            int L,U;
            cin >> L >> U;
            int best=0;
            for (int i=0; i < N; i++) {
                int j= lower_bound(matrix[i].begin(),matrix[i].end(), L) - matrix[i].begin();

                while (i + best < N && j + best < M && matrix[i+best][j+best] <=U) {
                    best++;
                }
            }
            cout << best<< "\n";
        }
        cout << "-\n";
            
    }
    return 0;
}