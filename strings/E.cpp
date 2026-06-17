#include <bits/stdc++.h>
using namespace std;
#define int long long

vector<int> prefix_function(const string& s) {
    int n = (int)s.size();
    vector<int> pi(n);

    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];

        while (j > 0 && s[i] != s[j])
            j = pi[j - 1];

        if (s[i] == s[j])
            j++;

        pi[i] = j;
    }

    return pi;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string s;

    while (cin >> N >> s) {
    map<string,int> freq;
    string melhor="";
    int maior=0;
    for (int i = 0; i + N <= s.size(); i++) {
        string sub = s.substr(i, N);

        freq[sub]++;
        if (freq[sub] > maior) {
            maior = freq[sub];
            melhor = sub;
        }
    }
    cout << melhor << '\n';
}
    return 0;
}