#include <bits/stdc++.h>
using namespace std;

int main() {
    int N; cin >> N;
    vector<int> arrows(1000001, 0);
    vector<int> ballons(N);
    for (int i=0; i < N; i++) {
        cin >> ballons[i];
    } 
    int shots = 0;
    for (auto i : ballons) {
        if (arrows[i] > 0) {
            arrows[i]--;
        }
        else {
            shots++;
        }
        arrows[i - 1]++;   
    }
    cout << shots << endl;
    return 0;
}