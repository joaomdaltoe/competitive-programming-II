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

    int T;cin>>T;
    while(T--) {
        string s; cin>>s;
        vector<int> sa = buildSuffixArray(s);
        vector<int> lcp = buildLCP(s, sa);
        int blength=0; string bstring="";
        for (int i=1; i < s.size(); i++) {
            if (lcp[i] > blength) {
                blength = lcp[i];
                bstring = s.substr(sa[i], blength);
            }
            else if (lcp[i] == blength && blength>0) {
                string alfabetico_first = s.substr(sa[i], blength);
                if (alfabetico_first < bstring)
                    bstring = alfabetico_first;
            }
        }

        if (blength == 0) cout << "No repetitions found!\n";
        else {
            int appears=0;
            for (int i=0; i+blength <=s.size();i++) {
                if (s.compare(i,blength,bstring) ==0) appears++;
            } //    = compare s.substr(i,blength) com bstring

            cout << bstring << " " << appears << "\n";
        }

    }

    return 0;
}