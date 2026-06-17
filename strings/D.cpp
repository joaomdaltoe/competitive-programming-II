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

    string s;
    while (getline(cin,s)) {
        if (s == ".") break;

        int n = s.size();
        vector<int> pi = prefix_function(s);

        int fim = pi[n-1]; 
        int parte = n-fim;

        if (n%parte == 0) { // se dividir n, é substring
            cout << n / parte << "\n";
        } else {
            cout << 1 << "\n";
        }
    }

    return 0;
}