#include <bits/stdc++.h>
using namespace std;
#define int long long

// A recursive DFS based function used by getSCCs()
// u        -> The vertex to be visited next
// disc[]   -> Stores discovery times of visited vertices
// low[]    -> Earliest visited vertex that can be reached
//             from subtree rooted with current vertex
// st       -> Stack to store all active DFS vertices
// inSt[]   -> Boolean array to check whether a node is in stack
// timer    -> Global time counter for discovery times
// allSCCs  -> Stores all strongly connected components
void findSCC(int u, vector<vector<int>> &adj, vector<int> &disc, vector<int> &low,
             vector<bool> &inSt, stack<int> &st, int &timer, vector<vector<int>> &allSCCs) {

    // Initialize discovery time and low value
    disc[u] = low[u] = ++timer;

    // Push current vertex to stack and mark it as in stack
    st.push(u);
    inSt[u] = true;

    // Go through all vertices adjacent to this
    for (int v : adj[u]) {

        // If v is not visited yet, then recur for it
        // Case 1: Tree edge
        if (disc[v] == -1) {

            findSCC(v, adj, disc, low, inSt, st, timer, allSCCs);

            // Check if the subtree rooted with v has a
            // connection to one of the ancestors of u
            low[u] = min(low[u], low[v]);
        }

        // Update low value of u only if v is still in stack
        // Case 2: Back edge (not cross edge)
        else if (inSt[v]) {
            low[u] = min(low[u], disc[v]);
        }
    }

    // If u is head node of SCC, pop the stack and store the SCC
    if (low[u] == disc[u]) {

        vector<int> scc;

        // Pop all vertices from stack till u is found
        while (true) {

            int x = st.top();
            st.pop();
            inSt[x] = false;

            scc.push_back(x);

            if (x == u)
                break;
        }

        // Store one strongly connected component
        allSCCs.push_back(scc);
    }
}

// The function to do DFS traversal.
// It uses findSCC() to find all strongly connected components
vector<vector<int>> getSCCs(vector<vector<int>> &adj) {

    int n = adj.size();

    vector<int> disc(n, -1);
    vector<int> low(n, -1);
    vector<bool> inSt(n, false);

    stack<int> st;
    int timer = 0;

    vector<vector<int>> allSCCs;

    // Call the recursive helper function to find SCCs
    // in DFS tree with vertex i
    for (int i = 1; i <= n-1; i++) {

        if (disc[i] == -1) {
            findSCC(i, adj, disc, low, inSt, st, timer, allSCCs);
        }
    }

    return allSCCs;
}

bool isCyclic(vector<vector<int>> &adj)
{
    int V = adj.size();
    // Array to store in-degree of each vertex
    vector<int> inDegree(V, 0); 
    queue<int> q; 
    // Count of visited (processed) nodes
    int visited = 0;           

    //Compute in-degrees of all vertices
    for (int u = 0; u < V; ++u)
    {
        for (int v : adj[u])
        {
            inDegree[v]++;
        }
    }

    //  Add all vertices with in-degree 0 to the queue
    for (int u = 0; u < V; ++u)
    {
        if (inDegree[u] == 0)
        {
            q.push(u);
        }
    }

    // Perform BFS (Topological Sort)
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        visited++;

        // Reduce in-degree of neighbors
        for (int v : adj[u])
        {
            inDegree[v]--;
            if (inDegree[v] == 0)
            {
                // Add to queue when in-degree becomes 0
                q.push(v);
            }
        }
    }

    //  If visited nodes != total nodes, a cycle exists
    return visited != V;
}

vector<int> topoSort(vector<vector<int>>& adj) {
    int n = adj.size();
    vector<int> indegree(n, 0);
    queue<int> q;
    vector<int> list;

    // Compute indegrees
    for (int i = 0; i < n; i++) {
        for (int next : adj[i])
            indegree[next]++;
    }

    // Add all nodes with indegree 0 
    // into the queue
    for (int i = 0; i < n; i++)
        if (indegree[i] == 0)
            q.push(i);

    // Kahn’s Algorithm (BFS)
    while (!q.empty()) {
        int top = q.front();
        q.pop();
        list.push_back(top);
        for (int next : adj[top]) {
            indegree[next]--;
            if (indegree[next] == 0)
                q.push(next);
        }
    }

    return list;
}

vector<int> reverseTopoSort(const vector<vector<int>>& adj) {
    int n = adj.size();

    vector<int> outdegree(n, 0);
    vector<vector<int>> radj(n);

    for (int u = 0; u < n; u++) {
        for (int v : adj[u]) {
            outdegree[u]++;
            radj[v].push_back(u);
        }
    }

    queue<int> q;

    for (int i = 0; i < n; i++) {
        if (outdegree[i] == 0) {
            q.push(i);
        }
    }

    vector<int> order;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        order.push_back(u);

        for (int prev : radj[u]) {
            outdegree[prev]--;

            if (outdegree[prev] == 0) {
                q.push(prev);
            }
        }
    }

    if ((int)order.size() != n) {
        return {};
    }

    return order;
}

int32_t main() {
    
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n; cin>>n;
    vector<vector<int>> adj(n+1);

    for (int i=1; i <= n; i++) {
        int f; cin >> f;
        adj[i].push_back(f);
    }

    vector<vector<int>> sccs = getSCCs(adj);

    if (sccs.size() == 1) {
        cout << 0 <<endl;
        return 0;
    }

    vector<int> comp(n + 1);
    vector<int> representante(sccs.size());

    for (int i = 0; i < sccs.size(); i++) {
        representante[i] = sccs[i][0];

        for (int v : sccs[i]) {
            comp[v] = i;
        }
    }

    vector<int> indeg(sccs.size(), 0);
    vector<int> outdeg(sccs.size(), 0);

    vector<int> nxt(sccs.size(), -1);

    for (int u = 1; u <= n; u++) {
        for (int v : adj[u]) {
            int cu = comp[u];
            int cv = comp[v];

            if (cu != cv) {
                outdeg[cu]++;
                indeg[cv]++;
                nxt[cu] = cv;
            }
        }
    }

    vector<int> sources;

    for (int c = 0; c < sccs.size(); c++) {
        if (indeg[c] == 0) {
            sources.push_back(c);
        }
    }

    cout << sources.size() << "\n";

    for (int i = 0; i < (int)sources.size(); i++) {
        int source = sources[i];

        int sink = source;
        while (nxt[sink] != -1) {
            sink = nxt[sink];
        }

        int nextSource = sources[(i + 1) % sources.size()];

        cout << representante[sink] << " " << representante[nextSource] << "\n";
    }

    return 0;
}