#include <bits/stdc++.h>
using namespace std;

// if exactly -1
// if com folga same
// if falta tenta com mais

int main() {
    int T;
    cin >> T;
    for (int tc=0; tc < T; tc++) {
        int n;
        cin >> n;
        vector<int> r(n+1);
        r[0] = 0;
        for (int i=1; i <= n; i++) {
            cin >> r[i];
        }

        int k=0;

        for (int i = 1; i <= n; i++) {
            k = max(k, r[i] - r[i - 1]);
        }
        int actual_k=k; 

        for (int i=1; i <= n; i++) {
            if ((r[i] - r[i-1]) == actual_k) {
                actual_k--;
            }
            else if ((r[i] - r[i-1]) > actual_k) {
                k++;
                break;
            }
        }
        cout << "Case "<<tc+1<<": "<<k<<"\n";        
    }
    return 0;
}
