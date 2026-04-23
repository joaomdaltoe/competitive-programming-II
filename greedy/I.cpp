#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; cin >> n;
    vector<int> pizzas(n*2);
    for (int i=0; i < n*2;i++) {
        cin >> pizzas[i];
    }
    sort(pizzas.begin(),pizzas.end());
    int counter=0;
    for (int i=0; i < n*2; i+=2) {
        counter += max(pizzas[i], pizzas[i+1]);
    }
    cout << counter << endl;


    return 0;
}