#include <bits/stdc++.h>
using namespace std;

#define int long long

using pii = pair<int, int>;
using vi = vector<int>;

const int INF = 4e18;
const int MOD = 131071;
// May have as many as 10000 digits
// divisible by 131071 or not

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int rem=0;

    while (cin >> s) {
        for (char ch : s) {
            if (ch == '#') {
                if (rem == 0) cout << "YES\n";
                else cout << "NO\n";

                rem = 0;
            } else {
                rem = (rem * 2 + (ch - '0')) % MOD;
            }
        }
    }

    return 0;
}