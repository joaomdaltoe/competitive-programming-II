#include <bits/stdc++.h>
using namespace std;

int main() {    
    int T; cin >> T;
    int caso=1;
    while (T--) {
        int N; cin >> N;
        vector<char> field(N);
        for (int i = 0; i < N; i++) {
            cin >> field[i];
        }

        int answer = 0;

        for (int i = 0; i < N; i++) {
            if (field[i] == '.') {
                answer++;
                i += 2;
            }
        }

        cout << "Case " << caso << ": " << answer << endl;
        caso++;
    }




    return 0;
}