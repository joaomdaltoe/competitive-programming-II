#include <bits/stdc++.h>
using namespace std;


int main() {
    int n;
    while(cin >> n) {
        int num_tracks;
        cin >> num_tracks;
        vector<int> tracks(num_tracks);
        for (int i=0; i < num_tracks; i++) {
            cin >> tracks[i];
        }
        int best_sum = -1;
        vector<int> best_subset;
        int limit_bmask = 1 << num_tracks; // se num_tracks=4, 4 zeros e 1
        for (int bmask = 0; bmask < limit_bmask; bmask++) {
            int sum = 0;
            vector<int> subset;
            for (int j=0; j < num_tracks; j++) {
                if (bmask & (1 << j)) {
                    sum += tracks[j];
                    subset.push_back(tracks[j]);
                }
            }
            if (sum<=n && sum > best_sum) {
                best_sum = sum;
                best_subset = subset;
            }
        }
        for (auto x : best_subset) {
            cout << x << " "; 
        }
        cout << "sum:"<<best_sum << "\n";
    }

    return 0;   
}