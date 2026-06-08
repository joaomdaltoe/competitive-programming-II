#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF 4000000000000000000LL

// Dijkstra = Shortest path, only works in non negative weighted graphs
// Bellman-Ford = Shortest path from S to every other node
// Floyd-Warshall = Shortest path from every pair of nodes in graph
// need to compute distance from every node to following for it to work
// Kruskal retorna custo da menor arvore geradora

vector<int> dijkstra(vector<vector<pair<int,int>>>& adj, int src) {

    int V = adj.size();

    // Min-heap (priority queue) storing pairs of (distance, node)
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    vector<int> dist(V, INF);

    // Distance from source to itself is 0
    dist[src] = 0;
    pq.emplace(0, src);

    // Process the queue until all reachable vertices are finalized
    while (!pq.empty()) {
        auto top = pq.top();
        pq.pop();

        int d = top.first;  
        int u = top.second; 

        // If this distance not the latest shortest one, skip it
        if (d > dist[u])
            continue;

        // Explore all neighbors of the current vertex
        for (auto &p : adj[u]) {
            int v = p.first; 
            int w = p.second; 

            // If we found a shorter path to v through u, update it
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;   
                pq.emplace(dist[v], v);
            }
        }
    }

    // Return the final shortest distances from the source
    return dist;
}

vector<int> bellmanFord(int V, vector<vector<pair<int,int>>>& adj, int src) {
    
    // Initially distance from source to all 
    // other vertices is not known(Infinite).
	vector<int> dist(V, INF);
	dist[src] = 0;
  
	// Relaxation of all the edges V times, not (V - 1) as we
    // need one additional relaxation to detect negative cycle
	for (int i = 0; i < V; i++) {
        for (int u = 0; u < V; u++) {
            for (auto [v, wt] : adj[u]) {

                if (dist[u] != INF && dist[u] + wt < dist[v]) {
                    
                    // If this is the Vth relaxation, then there is
                    // a negative cycle
                    if(i == V - 1)
                        return {-1};
                
                    // Update shortest distance to node v
                    dist[v] = dist[u] + wt;
                }
		    }
	    }
    }

    return dist;
}

vector<vector<int>> buildDistMatrix(int V, vector<vector<pair<int,int>>> &adj) {
    vector<vector<int>> dist(V, vector<int>(V, INF));

    // distância de um vértice para ele mesmo
    for (int i = 0; i < V; i++) {
        dist[i][i] = 0;
    }

    // preenche com as arestas do grafo
    for (int u = 0; u < V; u++) {
        for (auto [v, w] : adj[u]) {
            dist[u][v] = min(dist[u][v], w);
        }
    }

    return dist;
}

void floydWarshall(vector<vector<int>> &dist) {
    int V = dist.size();

    // for each intermediate vertex
    for (int k = 0; k < V; k++) {

        // Pick all vertices as source one by one
        for (int i = 0; i < V; i++) {

            // Pick all vertices as destination
            // for the above picked source
            for (int j = 0; j < V; j++) {

                // shortest path from i to j 
                if(dist[i][k] != INF && dist[k][j]!= INF )
                    dist[i][j] = min(dist[i][j],
                                     dist[i][k] + dist[k][j]);
            }
        }
    }
}

struct Edge {
    int u,v,w,id;
};

// Disjoint set data struture
class DSU {
    vector<int> parent, rank;

public:
    DSU(int n) {
        parent.resize(n);
        rank.resize(n);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            rank[i] = 1;
        }
    }

    int find(int i) {
        return (parent[i] == i) ? i : (parent[i] = find(parent[i]));
    }

     void unite(int x, int y) {
        int s1 = find(x), s2 = find(y);

        if (s1 != s2) {
            if (rank[s1] < rank[s2]) parent[s1] = s2;
            else if (rank[s1] > rank[s2]) parent[s2] = s1;
            else parent[s2] = s1, rank[s1]++;
        }
    }
};
bool comparator(const Edge &a, const Edge &b) {
    return a.w < b.w;
}

pair<int, vector<int>> kruskalsMSTBanned(int V, vector<Edge> &edges, int bannedId = -1) {
    DSU dsu(V);

    int cost = 0;
    int count = 0;
    vector<int> usedEdges;

    for (auto &e : edges) {
        if (e.id == bannedId) continue;

        if (dsu.find(e.u) != dsu.find(e.v)) {
            dsu.unite(e.u, e.v);

            cost += e.w;
            count++;
            usedEdges.push_back(e.id);

            if (count == V - 1) break;
        }
    }

    if (count != V - 1) {
        return {INF, {}};
    }

    return {cost, usedEdges};
}

// int main() {
    
//     // An edge contains source, destination and weight
//     vector<vector<int>> edges = {
//         {0, 1, 10}, {1, 3, 15}, {2, 3, 4}, {2, 0, 6}, {0, 3, 5}
//     };
    
//     cout<<kruskalsMST(4, edges);
    
//     return 0;
// }

int32_t main() {
    int tc; cin>> tc;
    while(tc--) {
        int n,m;
        cin>>n>>m;
        vector<vector<pair<int,int>>> adj(n+1);
        vector<Edge> edges;
        for (int i=0;i<m;i++) {
            int u,v,w;
            cin>>u>>v>>w;
            u--; v--;
            adj[u].push_back({v,w});
            adj[v].push_back({u,w});

            edges.push_back({u,v,w,i});
        }
        sort(edges.begin(), edges.end(), comparator);
        
        auto [S1, mstEdgemax] = kruskalsMSTBanned(n, edges);

        int S2 = INF;

        for (auto banned : mstEdgemax) {
            auto [cost, used] = kruskalsMSTBanned(n,edges, banned);
            S2 = min(S2,cost);
        }

        cout << S1 << " " << S2 << '\n';
    }
    return 0;
}