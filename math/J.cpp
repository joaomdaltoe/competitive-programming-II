#include <bits/stdc++.h>
using namespace std;

#define int long long

using pii = pair<int, int>;
using vi = vector<int>;

const int INF = 4e18;
const int MOD = 1e9 + 7;

vector<int> fatores;

void fatorarNumero(int n) {
    while (n % 2 == 0) {
        fatores.push_back(2);
        n /= 2;
    }
    
    for (int i = 3; i * i <= n; i += 2) {
        while (n % i == 0) {
            fatores.push_back(i);
            n /= i;
        }
    }
    
    if (n > 2) {
        fatores.push_back(n);
    }
}

int count_factor_in_factorial(int n, int p) {
    int cnt = 0;

    while (n > 0) {
        n /= p;
        cnt += n;
    }

    return cnt;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,m; while(cin>>n>>m) {
        bool divide = true;
        if (m == 0) {
            divide = false;
        } 
        else if (m == 1) {
            divide = true;
        } 
        else {
            fatores.clear();
            fatorarNumero(m);

            map<int, int> expoente;

            for (auto fat : fatores) {
                expoente[fat]++;
            }

            for (auto [p,e] : expoente) {
                int qtd_em_fatorial = count_factor_in_factorial(n,p);

                if (qtd_em_fatorial < e) {
                    divide = false; break;
                }
            }
        }

        if (divide) {
            cout << m << " divides " << n << "!\n";
        } else {
            cout << m << " does not divide " << n << "!\n";
        }
    }

    return 0;
}