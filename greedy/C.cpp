#include <bits/stdc++.h>
using namespace std;

int main () {
    int B,S;
    int caso = 1;
    while(cin >> B >> S && B != 0 && S != 0) {
        vector<int> bachelors(B);
        for (int i=0;i<B;i++) {
            int b; cin >> b;
            bachelors[i] = b;
        }
        for (int i=0;i<S;i++) {
            int s; cin >> s;
        }
        int youngest = 61;
        if ( B <= S) {
            cout << "Case " << caso << ": 0" << endl;
        }
        else if (B > S) {
            cout << "Case " << caso << ": " << B - S;
            cout << " ";
            for (auto b : bachelors) {
                if (b < youngest) {
                    youngest = b;
                }
            }
            cout << youngest << endl;
        }

        caso++;
    }
    return 0;
}