#include <bits/stdc++.h>
using namespace std;

/*
Veja que o máximo valor de y/x nunca será maior
que 1.000.000.000. Assim, note que k^n nunca terá
um n maior que 30, já que 2^30 = 1.073.741.824. 
É possível então simular para todo n entre 0 e 30, 
descobrindo cada k^n e vendo os pares y/x que podem 
ser iguais a k^n. Mas, descobrir todos os pares é lento. 
Note que y é sempre múltiplo de k^n. Para descobrir os 
pares, basta eu saber os múltiplos ‘y’ de k^n que ficam 
no intervalo l2-r2. Nem todos os y podem ser usados como 
membros de um dos pares, pois y/k^n pode gerar um valor x 
que fica fora do intervalo l1-r1. Assim, posso usar busca 
binária para saber qual é o menor múltiplo de k^n dentro do 
intervalo l2-r2 tal que x está dentro do intervalo l1-r1. 
Faço a mesma coisa para saber o maior múltiplo de k^n dentro 
do intervalo l2-r2 tal que x está dentro do intervalo l1-r1. 
Sabendo isso consigo descobrir quantos pares y/x consigo gerar
o k^n considerando o n atual (sabendo que n está entre 0-30).
*/


using ll = long long;

ll first_valid_x(ll l1, ll r1, ll l2, ll r2, ll p) {
    ll low = l1, high = r1;
    ll x = -1;

    while (low <= high) {
        ll mid = low + (high - low) / 2;
        ll y = mid * p;

        if (y >= l2) {
            x = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    if (x == -1) return -1;
    if (x * p > r2) return -1;

    return x;
}

ll last_valid_x(ll l1, ll r1, ll l2, ll r2, ll p) {
    ll low = l1, high = r1;
    ll x = -1;

    while (low <= high) {
        ll mid = low + (high - low) / 2;
        ll y = mid * p;

        if (y <= r2) {
            x = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    if (x == -1) return -1;
    if (x * p < l2) return -1;

    return x;
}

ll count_pairs(ll l1, ll r1, ll l2, ll r2, ll p) {
    ll left_x = first_valid_x(l1, r1, l2, r2, p);
    if (left_x == -1) return 0;

    ll right_x = last_valid_x(l1, r1, l2, r2, p);
    if (right_x == -1) return 0;

    return right_x - left_x + 1;
}

int main() {
    int t;
    cin >> t;

    while (t--) {
        ll k, l1, r1, l2, r2;
        cin >> k >> l1 >> r1 >> l2 >> r2;

        ll ans = 0;
        ll p = 1;

        while (true) {
            ans += count_pairs(l1, r1, l2, r2, p);

            if (p > r2 / k) break;
            p *= k;
        }
        cout << ans << "\n";
    }

    return 0;
}