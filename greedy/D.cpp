#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    while (cin >> N && N != 0) {
        vector<int> numbers(N);
        for(int i=0; i < N; i++) {
            cin >> numbers[i];
        }
        bool has_positive = false;
        bool first = true;

        for (int i = 0; i < N; i++) {
            if (numbers[i] > 0) {
                has_positive = true;
                if (!first) cout << " ";
                cout << numbers[i];
                first = false;
            }
        }

        if (!has_positive) {
            cout << 0;
        }
        cout << endl;
    }
    return 0;
}