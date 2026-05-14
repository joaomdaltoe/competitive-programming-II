#include <bits/stdc++.h>
using namespace std;
#define int long long
// E - Network - Pontos de articulação padrão
// Um ponto de articulação é um vértice que, se removido,
// faz o grafo deixar de ser conexo.

vector<vector<int>> adj;
vector<int> tin;
vector<int> low;
vector<bool> visited;
vector<bool> isArticulation;
int timer;

void dfs(int u, int parent) {
    visited[u] = true;
    tin[u] = low[u] = timer++;

    int children = 0;

    for (int v : adj[u]) {
        if (v == parent) continue;

        if (visited[v]) {
            low[u] = min(low[u], tin[v]);
        } else {
            dfs(v, u);

            low[u] = min(low[u], low[v]);

            if (parent != -1 && low[v] >= tin[u]) {
                isArticulation[u] = true;
            }

            children++;
        }
    }

    if (parent == -1 && children > 1) {
        isArticulation[u] = true;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;

    while (cin >> N && N != 0) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        adj.assign(N + 1, vector<int>());

        string line;

        while (getline(cin, line)) {
            if (line == "0") break;

            stringstream ss(line);

            int u;
            ss >> u;

            int v;
            while (ss >> v) {
                adj[u].push_back(v);
                adj[v].push_back(u);
            }
        }

        tin.assign(N + 1, -1);
        low.assign(N + 1, -1);
        visited.assign(N + 1, false);
        isArticulation.assign(N + 1, false);
        timer = 0;

        for (int i = 1; i <= N; i++) {
            if (!visited[i]) {
                dfs(i, -1);
            }
        }

        int ans = 0;

        for (int i = 1; i <= N; i++) {
            if (isArticulation[i]) {
                ans++;
            }
        }

        cout << ans << "\n";
    }

    return 0;
}