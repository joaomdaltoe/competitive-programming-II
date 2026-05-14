#include <bits/stdc++.h>
using namespace std;
#define int long long
// The Queen thinks that a challenge is good when,
// among the routes 
// from the start room to the end room, exactly 
// one of them is a simple path

// A simple path is a sequence of distinct rooms 
// such that each pair of consecutive
// rooms in the sequence is connected by a corridor
 
vector<vector<pair<int,int>>> adj;
vector<int> tin, low;
vector<bool> visited;
vector<bool> isBridge;
vector<pair<int,int>> edges;

int timer;

void dfs(int u, int parentEdge) {
    visited[u] = true;
    tin[u] = low[u] = timer++;

    for (auto [v, edgeId] : adj[u]) {
        if (edgeId == parentEdge) continue;

        if (visited[v]) {
            low[u] = min(low[u], tin[v]);
        } else {
            dfs(v, edgeId);

            low[u] = min(low[u], low[v]);

            if (low[v] > tin[u]) {
                isBridge[edgeId] = true;
            }
        }
    }
}
struct DSU { //ctrlv do geeks f geeks
    vector<int> parent, sz;

    DSU(int n) {
        parent.resize(n + 1);
        sz.assign(n + 1, 1);

        for (int i = 1; i <= n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b]) swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }
};

int32_t main() {
    int R,C,Q;
    while(cin >> R>>C>>Q && R!=0) {
        adj.assign(R + 1, {});
        edges.clear();
        isBridge.assign(C, false);

        for (int id = 0; id < C; id++) {
            int a, b;
            cin >> a >> b;

            edges.push_back({a, b});

            adj[a].push_back({b, id});
            adj[b].push_back({a, id});
        }
        tin.assign(R + 1, -1);
        low.assign(R + 1, -1);
        visited.assign(R + 1, false);
        timer = 0;

        for (int u = 1; u <= R; u++) {
            if (!visited[u]) {
                dfs(u, -1);
            }
        }
        DSU dsu(R);

        for (int id = 0; id < C; id++) {
            if (isBridge[id]) {
                auto [a, b] = edges[id];
                dsu.unite(a, b);
            }
        }

        for (int i = 0; i < Q; i++) {
            int S, T;
            cin >> S >> T;

            if (dsu.find(S) == dsu.find(T)) {
                cout << "Y\n";
            } else {
                cout << "N\n";
            }
        }
        cout << '-' << endl;
    }

    return 0;
}