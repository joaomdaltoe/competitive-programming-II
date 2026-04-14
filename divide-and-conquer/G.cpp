#include <bits/stdc++.h>
using namespace std;


int main() {
    int N;
    while (cin >> N) {
            
        vector<int> prices(N);
        for(int i=0; i < N; i++) {
            cin >> prices[i];
        }
        sort(prices.begin(),prices.end());

        int M;
        cin >> M;

        int start = 0, end = N-1;
        int least_diff = INT_MAX;
        int best_start = 0, best_end = 0;
        while (start < end) {
            int sum = prices[start] + prices[end];
            if (sum == M) {
                least_diff = min(least_diff, abs(prices[start] - prices[end]));
                best_start = start;
                best_end = end;
                start++;
                end--;
            } else if (sum < M) {
                start++;
            } else {
                end--;
            }
        }
        cout << "Peter should buy books whose prices are " << prices[best_start] << " and " << prices[best_end] << ".\n\n";

        cin.ignore(); 
    }
    return 0;
}