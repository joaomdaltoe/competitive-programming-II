#include <bits/stdc++.h>
using namespace std;

int main() {
    while (true) {      
        int t, n;
        cin >> t;
        cin >> n;
        if (n==0) break;
        vector<int> integers(n);
        for (int i=0; i < n; i++) {
            cin >> integers[i];
        }

        set<vector<int>, greater<vector<int>>> subsets;;
        int limit_bmask = 1 << n;
        for (int bmask = 0; bmask < limit_bmask; bmask++) {
            int sum = 0;
            vector<int> subset;
            for (int j=0; j < n; j++) {
                if (bmask & (1 << j)) {
                    sum += integers[j];
                    subset.push_back(integers[j]);
                }
            }
            if (sum==t) {
                subsets.insert(subset);
            }
        }
        cout << "Sums of " <<t<<":" << "\n";
        if (subsets.size() > 0) {
            for (vector<int> x: subsets) {
                for (int i = 0; i < x.size(); i++) {
                    if (i > 0) cout << "+";
                    cout << x[i];
                }
                cout << "\n";
            }
        }
        else {
            cout << "NONE" << "\n";
        }
    }
    return 0;
}