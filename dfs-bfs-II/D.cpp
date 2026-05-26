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
    for (int i = 0; i < n; i++) {

        if (disc[i] == -1) {
            findSCC(i, adj, disc, low, inSt, st, timer, allSCCs);
        }
    }

    return allSCCs;
}

bool isCyclic(vector<vector<int>> &adj, vector<int> &order)
{
    int V = adj.size();
    // Array to store in-degree of each vertex
    vector<int> inDegree(V, 0); 
    queue<int> q; 
    // Count of visited (processed) nodes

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
        order.push_back(u);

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
    return order.size() != V;
}

int32_t main() {
    
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n; cin >> n;

    vector<string> names(n);
    for (int i=0; i < n; i++) {
        cin >> names[i];
    }

    vector<vector<int>> adj(26);
    vector<vector<bool>> hasEdge(26, vector<bool>(26, false));

    bool impossible = false;

    for (int i=0; i < n-1; i++) {
        string s1 = names[i];
        string s2 = names[i+1];

        int length = min(s1.size(), s2.size());
        bool diference = false;

        for (int j=0; j <length;j++) {
            if (s1[j] != s2[j]) {
                int u = s1[j] - 'a';
                int v = s2[j] - 'a';

                if (!hasEdge[u][v]) {
                    adj[u].push_back(v);
                    hasEdge[u][v] = true;
                }

                diference = true;
                break;
            }
        }

        if (!diference && s1.size() > s2.size()) {impossible = true; break;}
    }
    if (impossible) {cout << "Impossible"; return 0;}

    vector<int> ordem;

    bool not_possible = isCyclic(adj,ordem);
    
    if (not_possible) {cout << "Impossible"; return 0;}
    
    for (auto x : ordem) cout << char(x+ 'a');

    cout << "\n";
    return 0;
}