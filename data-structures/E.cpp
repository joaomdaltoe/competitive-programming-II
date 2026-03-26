#include <iostream>
#include <algorithm>
#include <vector>
#include <set>
using namespace std;

int main() {
    int tc;
    while(true) {
        cin >> tc;
        if (tc==0) break;
        multiset<int> receipts;
        long long sum=0;
        for (auto i=0; i < tc; i++) {
            int n;
            cin >> n;
            for (auto j=0; j < n; j++) {
                int x;
                cin >> x;
                receipts.insert(x);
            }
            int smallest = *receipts.begin();
            int largest = *prev(receipts.end());
            sum += largest - smallest;
            receipts.erase(receipts.begin());
            receipts.erase(prev(receipts.end()));
        }
        cout << sum << "\n";
    }
    return 0;
}