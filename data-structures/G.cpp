#include <iostream>
#include <set> 
#include <iomanip>
#include <vector>
using namespace std;

int main () {
    int K;
    cin >> K;
    for (int tc=1; tc <= K; tc++) {
        int N;
        cin >> N;
        vector<set<int>> friends(N); //conjunto para cada amigo
        for (int i=0; i < N; i++) {
            int M;
            cin >> M;
            for (int j=0; j < M; j++) {
                int x;
                cin >> x;
                friends[i].insert(x);
            }
        }
        vector<int> freq(10001, 0);
        for (int i=0; i < N; i++) {
            for (int stamp : friends[i]) {
                freq[stamp]++;
            }
        }
        vector<int> unique_count(N, 0);
        for (int i=0; i < N; i++) {
            for (int stamp : friends[i]) {
                if (freq[stamp] == 1) unique_count[i]++;
            }
        } 
        int total_unique = 0;
        for (int i=0; i < N; i++) {
            total_unique += unique_count[i];
        }
        cout << "Case " << tc << ": ";
        if (total_unique == 0) {
            for (int i=0; i < N; i++) {
                cout << "0.000000%";
                if (i + 1 < N) cout << " ";
            }
        } else {
            for (int i=0; i < N; i++) {
                double percentage_unique = 100.0 * unique_count[i] / total_unique;
                cout << fixed << setprecision(6) << percentage_unique << "%";
                if (i + 1 < N) cout << " ";
            }
        }
        cout << "\n";
    }
    return 0;
}