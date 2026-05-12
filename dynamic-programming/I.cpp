#include <bits/stdc++.h>
using namespace std;

#define int long long
const int MAX_N=200000 + 5;
const int LOG=20;
vector<int>children[MAX_N];
int up[MAX_N][LOG];
int depth[MAX_N];

int get_lca(int a, int b) {
    if (depth[a] < depth[b]) swap(a, b);

    for (int j = LOG - 1; j >= 0; j--) {
        if (depth[a] - (1LL << j) >= depth[b]) {
            a = up[a][j];
        }
    }

    if (a == b) return a;

    for (int j = LOG - 1; j >= 0; j--) {
        if (up[a][j] != up[b][j]) {
            a = up[a][j];
            b = up[b][j];
        }
    }

    return up[a][0];
}


int32_t main() {
    int n,q;
    cin >>n>>q;
    
    up[1][0]=1;
    depth[1]=0;

    for (int j = 1; j < LOG; j++) {
        up[1][j] = 1;
    }

    for (int i = 2; i <= n; i++) {
        int boss;
        cin >> boss;

        up[i][0] = boss;
        depth[i] = depth[boss] + 1;

        for (int j = 1; j < LOG; j++) {
            up[i][j] = up[up[i][j - 1]][j - 1];
        }
    }

    while (q--) {
        int a, b;
        cin >> a >> b;

        cout << get_lca(a, b) << '\n';
    }

    return 0;
}