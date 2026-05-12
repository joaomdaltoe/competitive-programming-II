#include <bits/stdc++.h>
using namespace std;

int main() {
    string s,t;
    cin >> s >> t;
    int a = s.size(), b = t.size();
    vector<vector<int>> dp(a+1, vector<int>(b+1));
    for (int i = 0; i <= a; i++) {
        for (int j = 0; j <= b; j++) {
            if (i == 0 || j == 0) dp[i][j] = 0;
            else if (s[i-1] == t[j-1]) dp[i][j] = dp[i-1][j-1] + 1;
            else dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
        }
    }

    string answer="";
    int i = a, j = b;
    while (i>0 && j>0) {
        if (s[i-1] == t[j-1]) {
            answer += s[i-1];
            i--; j--;
        }
        else {
            if (dp[i-1][j] > dp[i][j-1]) {
                i--;
            } else j--;
        }
    }
    reverse(answer.begin(), answer.end());
    cout << answer << endl;


    return 0;
}