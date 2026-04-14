#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
const int LOG = 25; //2^25 > 200000

int up[MAXN][LOG];

int jump(int x, int k) {
    for (int j = 0; j < LOG; j++) {
        if (k & (1 << j)) {
            x = up[x][j];
            if (x == 0) return -1;
        }
    }
    return x;
}

int main() {
    int n, q;
    cin >> n >> q;

    vector<int> parent(n + 1);
    parent[1] = 0; // diretor

    for (int i = 2; i <= n; i++) {
        cin >> parent[i];
    }

    // build
    for (int i = 1; i <= n; i++) {
        up[i][0] = parent[i];
    }

    for (int j = 1; j < LOG; j++) {
        for (int i = 1; i <= n; i++) {
            if (up[i][j-1])
                up[i][j] = up[up[i][j-1]][j-1];
        }
    }

    // queries
    while (q--) {
        int x, k;
        cin >> x >> k;

        int ans = jump(x, k);
        cout << ans << "\n";
    }
}