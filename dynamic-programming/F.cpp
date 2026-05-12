#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int price,n;
        cin >> price;
        cin >> n;
        vector<int> moneys(n);
        int maxsum = 0;
        for (int i=0;i<n;i++) {
            cin >> moneys[i];
            maxsum += moneys[i];
        }

        vector<int> dp(maxsum+1, 10001);
        dp[0]=0;

        for (int x : moneys) {
            for (int i = maxsum-x; i >=0;i--) {
                if (dp[i] != 10001) {
                    dp[i+x] = min(dp[i+x],dp[i]+1);
                }
            }
        }

        for (int i = price; i <= maxsum; i++) {
            if (dp[i] != 10001) {
                cout << i << " " << dp[i] << "\n";
                break;
            }
        }
    
    }
    return 0;
}