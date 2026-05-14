#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int v,e;
        cin >> v >> e;

        vector<vector<int>> adjs(v);

        for (int i=0; i < e; i++) {
            int u,v;
            cin >> u >> v;

            adjs[u].push_back(v);
            adjs[v].push_back(u);
        }
        
        vector<int> colors(v,-1);
        bool possible = true;
        int answer = 0;

        for (int s=0; s< v;s++) {
            if (colors[s]!= -1) continue;

            queue<int> q;
            colors[s] = 0;
            q.push(s);

            int cnt0 = 0;
            int cnt1 = 0;

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                if (colors[u] == 0) cnt0++;
                else cnt1++;

                for (int neighbor : adjs[u]) {
                    if (colors[neighbor] == -1) {
                        colors[neighbor] = 1 - colors[u];
                        q.push(neighbor);
                    } else if (colors[neighbor] == colors[u]) {
                        possible = false;
                    }
                }
            }
            if (cnt0 + cnt1 == 1) {
                answer += 1;
            } else {
                answer += min(cnt0, cnt1);
            }
        }

        if (possible) {
            cout << answer << "\n";
        }
        else cout << "-1" << "\n";
    }
    return 0;
}