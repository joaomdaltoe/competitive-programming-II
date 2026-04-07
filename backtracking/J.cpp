#include <bits/stdc++.h>

using namespace std;

int n, m, i1, i2, d1, d2;
vector<pair<int, int>> pieces;
vector<bool> used;

bool backtrack(int pos, int number_to_match) {
    if (pos == n) {
        return number_to_match == d1;
    }
    for (int i=0; i<m;i++) {
        if(used[i]) continue;

        int a = pieces[i].first;
        int b = pieces[i].second;

        if (a == number_to_match) {
            used[i] = true;
            if (backtrack(pos + 1, b)) return true;
            used[i] = false;
        }

        if (b == number_to_match) {
            used[i] = true;
            if (backtrack(pos + 1, a)) return true;
            used[i] = false;
        }
    }

    return false;
}

int main() {
    while (cin >> n && n != 0) {
        cin >> m;
        cin >> i1 >> i2;
        cin >> d1 >> d2;

        pieces.clear();
        pieces.resize(m);
        used.assign(m, false);

        for (int i=0; i<m;i++) {
            cin >> pieces[i].first >> pieces[i].second;
        }

        cout << (backtrack(0, i2) ? "YES" : "NO") << endl;
    }
    return 0;
}