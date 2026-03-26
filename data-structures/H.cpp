#include <iostream>
#include <algorithm>
#include <vector>
#include <set>

using namespace std;

int main() {
    int n;
    int tc=1;
    while (true) {
        cin >> n;
        if (n==0) break;
        vector<int> int_set(n);
        for (auto i=0; i < n; i++) {
            cin >> int_set[i];
        }
        int m;
        cin >> m;
        vector<int> query_set(m);
        for (auto i=0; i < m; i++) {
            cin >> query_set[i];
        }
        //logica
        cout << "Case " << tc << ":" << "\n";
        for (int q=0; q < m; q ++) {
            int closest_sum = int_set[0] + int_set[1];
            for (int i=0; i < n; i++) {
                for (int j= i+1; j < n; j++) {
                    int sum = int_set[i] + int_set[j];
                    if (abs(query_set[q] - sum) < abs(query_set[q] - closest_sum))  closest_sum = sum;
                }
            }
        cout << "Closest sum to "<< query_set[q] << " is "<< closest_sum << "." << "\n";
        }
        
        tc++;
    }
    return 0;
}