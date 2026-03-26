#include <iostream>
#include <algorithm>
#include <vector>
#include <bitset>

using namespace std;

bool fill_bitset(bitset<1000001>& busy, int start, int end) {
    bool conflict = false;
    int limit = min(1000001, end);
    for (int i = start; i < limit; i++) {
        if (busy[i]) conflict = true;
        busy.set(i);
    }
    return conflict;
}

int main() {
    while (true) {
        int n,m;
        bool conflict = false;
        cin >> n >> m;
        bitset<1000001> busy;
        if (n == 0 && m == 0) break;
        for (int i=0; i < n; i++) {
            int a,b;
            cin >> a >> b;
            if (fill_bitset(busy,a,b)) conflict = true;
        }
        for (int i=0; i < m; i++) {
            int a,b,c;
            cin >> a >> b >> c;
            int cstart = a, cend = b;
            while (cstart < 1000001) {
                if (fill_bitset(busy, cstart, cend)) conflict = true;
                cstart += c;
                cend += c;
            }
        }
        if (conflict) cout << "CONFLICT" << "\n";
        else cout << "NO CONFLICT" << "\n";
    }
    return 0;
}