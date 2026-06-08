#include <bits/stdc++.h>
using namespace std;

#define int long long

struct Edge {
    int u, v, w, id;
};

// Disjoint Set Union
class DSU {
    vector<int> parent, rnk;

public:
    DSU(int n) {
        parent.resize(n);
        rnk.assign(n, 1);

        for (int i = 0; i < n; i++) {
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

        if (rnk[a] < rnk[b]) {
            parent[a] = b;
        } else if (rnk[a] > rnk[b]) {
            parent[b] = a;
        } else {
            parent[b] = a;
            rnk[a]++;
        }
    }
};

void dfsBridge(
    int u,
    int parentEdge,
    vector<vector<pair<int,int>>> &aux,
    vector<int> &tin,
    vector<int> &low,
    vector<string> &ans,
    int &timer
) {
    tin[u] = low[u] = timer++;

    for (auto [v, edgeId] : aux[u]) {
        if (edgeId == parentEdge) continue;

        if (tin[v] != -1) {
            // back edge
            low[u] = min(low[u], tin[v]);
        } else {
            dfsBridge(v, edgeId, aux, tin, low, ans, timer);

            low[u] = min(low[u], low[v]);

            // Se essa aresta é ponte no grafo auxiliar,
            // ela aparece em toda MST.
            if (low[v] > tin[u]) {
                ans[edgeId] = "any";
            }
        }
    }
}

vector<string> classifyEdgesInMST(int n, vector<Edge> &edges) {
    int m = edges.size();

    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) {
        return a.w < b.w;
    });

    DSU dsu(n);
    vector<string> ans(m, "none");

    int i = 0;

    while (i < m) {
        int j = i;

        while (j < m && edges[j].w == edges[i].w) {
            j++;
        }

        map<int, int> compToNode;
        vector<vector<pair<int,int>>> aux;

        auto getNode = [&](int comp) {
            if (!compToNode.count(comp)) {
                int newId = aux.size();
                compToNode[comp] = newId;
                aux.push_back({});
            }

            return compToNode[comp];
        };

        for (int k = i; k < j; k++) {
            int ru = dsu.find(edges[k].u);
            int rv = dsu.find(edges[k].v);

            if (ru == rv) {
                ans[edges[k].id] = "none";
            } else {
                ans[edges[k].id] = "at least one";

                int a = getNode(ru);
                int b = getNode(rv);

                aux[a].push_back({b, edges[k].id});
                aux[b].push_back({a, edges[k].id});
            }
        }

        int sz = aux.size();
        vector<int> tin(sz, -1), low(sz, -1);
        int timer = 0;

        for (int node = 0; node < sz; node++) {
            if (tin[node] == -1) {
                dfsBridge(node, -1, aux, tin, low, ans, timer);
            }
        }

        for (int k = i; k < j; k++) {
            dsu.unite(edges[k].u, edges[k].v);
        }

        i = j;
    }

    return ans;
}


int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<Edge> edges;
    edges.reserve(m);

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        u--;
        v--;

        edges.push_back({u, v, w, i});
    }

    vector<string> ans = classifyEdgesInMST(n, edges);

    for (int i = 0; i < m; i++) {
        cout << ans[i] << '\n';
    }

    return 0;
}