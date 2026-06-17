#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int correct_count=0;
    while (getline(cin,s)) {

        int posicaoIgual = s.find('=');
        int posicaoOperador;
        char operacao;
        if (s.find('+') != string::npos) {
            posicaoOperador = s.find("+");
            operacao = '+';
        } else {
            posicaoOperador = s.find("-");
            operacao = '-';
        }

        int a = stoi(s.substr(0,posicaoOperador));
        int b = stoi(s.substr(posicaoOperador + 1, posicaoIgual - posicaoOperador - 1));

        string resposta = s.substr(posicaoIgual + 1);

        if (resposta == "?") continue;

        int c = stoi(resposta);
        int correto;
        if (operacao == '+') {
            correto = a+b;
        } else {
            correto = a-b;
        }
        if (correto == c) correct_count++;
    }
    cout << correct_count << '\n';
    return 0;
}