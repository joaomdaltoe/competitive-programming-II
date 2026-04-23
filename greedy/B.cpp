#include <bits/stdc++.h>
using namespace std;

// closed interval [x − r, x + r]
// x pos, r radius


int main() {
    int L, G; 
    while(cin >> L >> G && L!=0 && G!=0) {
        vector<pair<int,int>> intervals(G);
        for (int i=0; i < G; i++) {
            int x,r; cin >> x >> r;
            int start = x-r; int end = x+r;
            intervals[i].first = start;
            intervals[i].second = end;
            }

        sort(intervals.begin(),intervals.end());
        int covered = 0;
        int used = 0;
        int i=0;
        bool passed = true;

        while (covered < L) {
            int far = covered;

            while (i < G && intervals[i].first <= covered) {
                far = max(far, intervals[i].second);
                i++;
            }
            if (far == covered) {
                passed = false;
                break;
            }
            used++;
            covered = far;
        }
        if (!passed) cout << -1 << endl;
        else cout << G-used<<endl;
    }
    return 0;
}