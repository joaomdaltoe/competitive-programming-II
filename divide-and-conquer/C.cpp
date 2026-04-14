#include <bits/stdc++.h>
using namespace std;

/*
A: the total amount to pay if your consumptions were billed together; and
B: the absolute value of the difference between the amounts of your bills

significa que 
A = eu + vizinho
B = |eu - vizinho|

eu <= vizinho sempre
*/

/*
Electric Bill - Busca binária pela resposta. 
Primeiramente crie funções para converter de ]
consumo para valor de conta e de valor de conta
para consumo. Depois tente adivinhar (usando busca binária)
qual o seu consumo. Para saber do vizinho basta subtrair
do total consumido. Converta para valor de conta e veja se
a diferença é exatamente B. Se for menor ou maior, vá para a direção correta na busca binária.
*/

int convert(int c) { //converte total para americus
    int cost = 0;

    if (c > 1000000) {
        cost += (c - 1000000) * 7;
        c = 1000000;
    }
    if (c > 10000) {
        cost += (c - 10000) * 5;
        c = 10000;
    }
    if (c > 100) {
        cost += (c - 100) * 3;
        c = 100;
    }

    cost += c * 2;

    return cost;
}

int consumption(int cost) { //inversa da convert
    int c = 0;

    if (cost <= 100 * 2) {
        return cost / 2;
    }

    cost -= 100 * 2;
    c += 100;

    if (cost <= 9900 * 3) {
        c += cost / 3;
        return c;
    }

    cost -= 9900 * 3;
    c += 9900;

    if (cost <= 990000 * 5) {
        c += cost / 5;
        return c;
    }

    cost -= 990000 * 5;
    c += 990000;

    c += cost / 7;

    return c;
}

int main() {
    int A,B;
    while (cin >> A >> B && A!=0 && B!=0) {
        int total = consumption(A);

        //bsearch
        int low=0, high = total;

        while (low<=high) {
            int mid = (low+high)/2;

            int eu = mid;
            int vizinho = total - eu;

            int diference = convert(vizinho) - convert(eu);

            if (diference == B) {
                cout << convert(eu) << "\n";
                break;
            }
            else if (diference > B) { //eu pago de menos
                low = mid+1;
            }
            else if (diference < B) { //eu pago de mais
                high = mid-1;
            }
        }
    }
    return 0;
}