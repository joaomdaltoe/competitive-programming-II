#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF 1e18

// Dijkstra = Shortest path, only works in non negative weighted graphs
// Bellman-Ford = Shortest path from S to every other node
// Floyd-Warshall = Shortest path from every pair of nodes in graph
// need to compute distance from every node to following for it to work

vector<int> dijkstra(vector<vector<pair<int,int>>>& adj, int src) {

    int V = adj.size();

    // Min-heap (priority queue) storing pairs of (distance, node)
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    vector<int> dist(V, INT_MAX);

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

int32_t main() {

    string s1,s2;

    cin >> s1 >> s2;
    if (s1.size() != s2.size()) {cout << -1 << '\n'; return 0;}
    int n;
    cin >> n;

    vector<vector<pair<int,int>>> adj(26);

    for (int i=0; i < n; i++) {
        char u,v;
        int w;
        cin >> u >> v >> w;

        int index_u = u - 'a';
        int index_v = v - 'a';
        adj[index_u].push_back({index_v,w});
    }

    vector<vector<int>> dist = buildDistMatrix(26, adj);

    floydWarshall(dist);

    int cost = 0;
    string ans="";

    for (int i=0; i < s1.size(); i++) {

        int a = s1[i] - 'a';
        int b = s2[i] - 'a';
        
        int bcost = INF;
        int bletter = -1;

        for (int j=0; j < 26; j++) {
            if (dist[a][j] == INF || dist[b][j] == INF) continue;

            int c = dist[a][j] + dist[b][j];

            if (c < bcost) {
                bcost = c;
                bletter = j;
            }
        }

        if (bletter == -1) {cout << -1 << '\n'; return 0;}

        cost += bcost;
        ans.push_back(char('a'+bletter));
    }



    cout << cost << "\n";
    cout << ans << "\n";

    return 0;
}