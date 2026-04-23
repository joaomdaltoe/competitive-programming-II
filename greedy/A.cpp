#include <bits/stdc++.h>
using namespace std;

// apenas uso cada uma das próximas moedas 
// se a soma acumulada delas não é maior ou igual
// a outra moeda que possa existir

int main() {
    int T; cin >> T;
    while(T--) {
        int n; cin >> n;
        vector<int> coins(n);
        for (int i=0; i < n;i++) {
            cin >> coins[i]; 
        }
        int total = coins[0]; 
        int used = 1;
        for (int i=1; i < n-1; i++) {
            if ((coins[i] + total) < coins[i+1]) {
                total += coins[i];
                used++;
            }
        }
        if (n > 1) used++;
        
        cout << used << endl;
    }
    return 0;
}