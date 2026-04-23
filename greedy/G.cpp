#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    long long K;
    cin >> N >> K;

    const int MAXF = 1000000;

    vector<long long> freq(MAXF + 1, 0);
    vector<int> digitSum(MAXF + 1, 0);
    vector<int> nxt(MAXF + 1, 0);

    int maxFlower = 0;

    for (int i = 0; i < N; i++) {
        int x;
        cin >> x;
        freq[x]++;
        maxFlower = max(maxFlower, x);
    }

    for (int x = 1; x <= maxFlower; x++) {
        digitSum[x] = digitSum[x / 10] + (x % 10);
        nxt[x] = x - digitSum[x];
    }

    vector<long long> visits = freq;

    for (int x = maxFlower; x >= 1; x--) {
        if (K <= visits[x]) {
            cout << digitSum[x] << "\n";
            return 0;
        }

        K -= visits[x];
        visits[nxt[x]] += visits[x];
    }

    cout << 0 << "\n";
    return 0;
}