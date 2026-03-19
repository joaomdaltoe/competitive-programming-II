#include <iostream>
#include <vector>

using namespace std;

/* bit operations
&   // AND
|   // OR
^   // XOR
~   // NOT
<<  // shift para a esquerda
>>  // shift para a direita
*/

int main() {

    int N;
    cin >> N;
    vector<int> input_list(N);
    for (int i=0; i<N; i++) {
        int a;
        cin >> a;
        input_list[i] = a;
    }

    vector<int> count(31);
    vector<int> answer(N); 

    for (int x : input_list) {
        for (int b = 0; b <= 30; b++) {
            if (x & (1LL << b)) {
                count[b]++;
            }
        }
    }

    for (int i = 0; i < N; i++) {
        for (int b = 30; b >= 0; b--) {
            if (count[b] > 0) {
                answer[i] |= (1LL << b);
                count[b]--;
            }
        }
    }

    for (int x : answer){
        cout << x << " ";
    }

    return 0;
}