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

vector<int> sort_cyclic_shifts(const string& s) {
    int n = s.size();
    const int alphabet = 256;

    vector<int> p(n), c(n), cnt(max(alphabet, n), 0);

    for (int i = 0; i < n; i++)
        cnt[(unsigned char)s[i]]++;

    for (int i = 1; i < alphabet; i++)
        cnt[i] += cnt[i - 1];

    for (int i = 0; i < n; i++)
        p[--cnt[(unsigned char)s[i]]] = i;

    c[p[0]] = 0;
    int classes = 1;

    for (int i = 1; i < n; i++) {
        if (s[p[i]] != s[p[i - 1]])
            classes++;
        c[p[i]] = classes - 1;
    }

    vector<int> pn(n), cn(n);

    for (int h = 0; (1LL << h) < n; h++) {
        for (int i = 0; i < n; i++) {
            pn[i] = p[i] - (1LL << h);
            if (pn[i] < 0)
                pn[i] += n;
        }

        fill(cnt.begin(), cnt.begin() + classes, 0);

        for (int i = 0; i < n; i++)
            cnt[c[pn[i]]]++;

        for (int i = 1; i < classes; i++)
            cnt[i] += cnt[i - 1];

        for (int i = n - 1; i >= 0; i--)
            p[--cnt[c[pn[i]]]] = pn[i];

        cn[p[0]] = 0;
        classes = 1;

        for (int i = 1; i < n; i++) {
            pair<int, int> cur = {
                c[p[i]],
                c[(p[i] + (1LL << h)) % n]
            };

            pair<int, int> prev = {
                c[p[i - 1]],
                c[(p[i - 1] + (1LL << h)) % n]
            };

            if (cur != prev)
                classes++;

            cn[p[i]] = classes - 1;
        }

        c.swap(cn);
    }

    return p;
}

// implementacao nlogn
vector<int> buildSA(string s) {
    s += char(0);

    vector<int> sa = sort_cyclic_shifts(s);

    // remove o sufixo que começa na sentinela
    sa.erase(sa.begin());

    return sa;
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
    string s;
    while(getline(cin, s)) {
        int n; cin>>n;
        vector<int> sa = buildSA(s);


    for (int i = 0; i < n; i++) {
        int query;
        cin >> query;

        if (i) cout << ' ';
        cout << sa[query];
    }
        cout << "\n";

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return 0;
}