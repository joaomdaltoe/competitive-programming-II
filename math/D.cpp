#include <bits/stdc++.h>
using namespace std;

#define int long long

using pii = pair<int, int>;
using vi = vector<int>;

const int INF = 4e18;
const int MOD = 1e9 + 7;

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int z,i,m,l;
    int tc=0;
    while (cin >> z >> i >> m >> l) {
        if (z==0 && i==0 && m==0 && l==0) break;
        vector<int> j(10005, -1);

        int prox=0;
        while(j[l]==-1) {
            j[l] = prox;
            prox++;
            l = (z*l+i)%m;
        }
        int ans = prox - j[l];
        cout << "Case "<<++tc <<": "<< ans <<'\n';
    }
    // cin >> t;

    return 0;
}