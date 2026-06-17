#include <bits/stdc++.h>
using namespace std;
#define int long long

vector<int> prefix_function(const vector<int>& v) {
    int n = (int)v.size();
    vector<int> pi(n);

    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];

        while (j > 0 && v[i] != v[j])
            j = pi[j - 1];

        if (v[i] == v[j])
            j++;

        pi[i] = j;
    }

    return pi;
}

// guarda sufixos em ordem alfabetica
// Ex GAGAGAG
// suffix_array = 5 3 1 6 4 2 0
// sufixo 5 = AG
// sufixo 3 = AGAG
// sufixo 1 = AGAGAG
// sufixo 6 = G
// sufixo 4 = GAG
// sufixo 2 = GAGAG
// sufixo 0 = GAGAGAG
vector<int> buildSuffixArray(const string& s) {
    int n=s.size();
    vector<int> suffix_array(n);

    iota(suffix_array.begin(), suffix_array.end(), 0); //preenche incrementalmente

    sort(suffix_array.begin(), suffix_array.end(), [&](int a, int b) {
        while (a < n && b < n) {
            if (s[a] != s[b])
                return s[a] < s[b];
            a++;
            b++;
        }

        return a == n && b != n;
    });

    return suffix_array;
}

// retorna lista do maior prefixo em comum
// lcp[i] é o maior prefixo comum entre s.substr(sa[i]) e s.substr(sa[i-1])
vector<int> buildLCP(const string& s, const vector<int>& sa) {
    int n = s.size();
    vector<int> longest_commom_prefix(n, 0);

    for (int i = 1; i < n; i++) {
        int a = sa[i];
        int b = sa[i - 1];

        int len = 0;

        while (a + len < n && b + len < n && s[a + len] == s[b + len])
            len++;

        longest_commom_prefix[i] = len;
    }

    return longest_commom_prefix;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,w; cin>>n>>w;
    vector<int> towers(n);
    vector<int> walls(w);
    
    for (int i=0; i < n; i++ ){
        cin >> towers[i];
    }
    for (int i=0; i < w; i++ ){
        cin >> walls[i];        
    }

    if (w == 1) {cout << n << "\n"; return 0;}

    vector<int> difs_t(n-1);
    vector<int> difs_w(w-1);

    for (int i=0; i+1 < n; i++ ){
        difs_t[i] = towers[i+1]-towers[i];
    }
    for (int i=0; i+1 < w; i++ ){
        difs_w[i] = walls[i+1]-walls[i];
    }

    vector<int> combine_tw;
    const int mid=LLONG_MAX;

    for (int x : difs_w)
        combine_tw.push_back(x);

    combine_tw.push_back(LLONG_MAX);

    for (int x : difs_t)
        combine_tw.push_back(x);
    
    vector<int> pi = prefix_function(combine_tw);

    int ans=0;
    int wall_size = w-1;

    for (auto x:pi) {
        if (x == wall_size) ans++;
    }
    cout<<ans<<'\n';


    return 0;
}