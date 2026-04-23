#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    int caso=1;
    while (T--) {
        int N, D;
        cin >> N >> D;
        vector<pair<char, int>> stones;
        stones.push_back({'B', 0}); // left margin
        stones.push_back({'B', 0});
        for (int i = 0; i < N; i++) {
            //extrair da string S-M, sendo S o tipo de pedra B ou S e M a distancia da margem esquerda
            string s;
            cin >> s;
            char type = s[0];
            int position = stoi(s.substr(2));
            if (type == 'B') {
                stones.push_back({type, position});
                stones.push_back({type, position});
            } else {
                stones.push_back({type, position});
            }
        }
        stones.push_back({'B', D}); // right margin
        stones.push_back({'B', D});


        int min_max_jump = stones[1].second - stones[0].second;
        for (int i = 2; i < stones.size(); i++) {
            int jump = stones[i].second - stones[i-2].second;
            min_max_jump = max(min_max_jump, jump);
        }

        cout << "Case " << caso << ": " << min_max_jump << endl;
        caso++;
    }
    return 0;
}