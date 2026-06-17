#include <bits/stdc++.h>
using namespace std;
#define int long long

vector<int> prefix_function(const string& s) { // sufixo de prev de certo size == prefixo de current com certo size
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

int aux_prefix_function(string prev, string cur) {
    string aux = cur + "-" + prev;
    vector<int> pi = prefix_function(aux);
    return pi.back();

}
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N; cin >>N;
    for (int i=0; i < N; i++) {
        int k,w; cin>>k>>w;
        string previous; cin >> previous;

        int ans = k;

        for (int j=1; j < w;j++) {
            string s; cin >> s;

            if (s == previous) continue;

            int sobrepoe = aux_prefix_function(previous, s);

            ans += k - sobrepoe;

            previous = s;
        }
        cout << ans << "\n";
    }
    return 0;
}