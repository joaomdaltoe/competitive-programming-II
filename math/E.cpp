#include <bits/stdc++.h>
using namespace std;

#define int long long

using pii = pair<int, int>;
using vi = vector<int>;

const int INF = 4e18;
const int MOD = 1e9 + 7;
const int MAX = 4294967295ULL;
vector<int> catalan;
void init() {
    catalan.push_back(1);

    for (int nodes = 1; ; nodes++) {
        int atual = 0;

        for (int left = 0; left < nodes; left++) {
            int right = nodes - 1 - left;
            atual += catalan[left] * catalan[right];
        }

        catalan.push_back(atual);

        if (atual > MAX) break;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    init();

    int n;

    while (cin >> n) {
        for (int nodes = 1; nodes < catalan.size(); nodes++) {
            if (catalan[nodes] == n) {
                cout << nodes << '\n';
                break;
            }
        }
    }

    return 0;
}