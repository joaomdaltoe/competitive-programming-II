#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while(t--) {
        int n, p;
        bool ans=false;
        cin >> n;
        cin >> p;
        vector<int> lenght(p);
        for (int j=0; j < p; j++) {
            cin >> lenght[j];
        }

        int limit_bmask = 1 << p; // se p=4, 4 zeros e 1
        for (int bmask = 0; bmask < limit_bmask; bmask++) {
            int sum = 0;
            for (int j=0; j < p; j++) {
                if (bmask & (1 << j)) {
                    sum += lenght[j];
                }
            }
            if (sum==n) {
                ans=true;
            }
        }
    if (ans) {
        cout << "YES" << "\n";
    }
    else {
        cout << "NO" << "\n";
    }
    }

    return 0;   
}