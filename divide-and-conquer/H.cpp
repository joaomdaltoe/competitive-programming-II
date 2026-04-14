#include <bits/stdc++.h>
using namespace std;

long long calculate(long long a, long long b) {
    if (b == 0) return 1;

    long long result = calculate(a, b / 2);
    result = (result * result) % 1000000007;

    if (b % 2) {
        result = (result * a) % 1000000007;
    }

    return result;
}

int main() {
    int n;
    cin >> n;
    for (int i=0; i < n; i++) {
        long long a,b;
        cin >> a >> b;
        cout << calculate(a,b) << endl;
    }
    return 0;
}