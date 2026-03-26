#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void dfs(int u, int p, const vector<vector<int>>& tree, vector<int>& parent, vector<int>& subtree) {
    parent[u] = p;
    subtree[u] = 1;

    for (int v : tree[u]) {
        if (v == p) continue;
        dfs(v, u, tree, parent, subtree);
        subtree[u] += subtree[v];
    }
}

int main() {
    int n;
    cin >> n;
    vector<vector<int>> tree(n+1);
    for (int i=0; i < n -1;i++) {
        int a, b;
        cin >> a >> b;
        tree[a].push_back(b);
        tree[b].push_back(a);
    }
    vector<int> parent(n + 1);
    vector<int> subtree(n + 1);
    dfs(1,0,tree,parent,subtree);
    int u=1;
    while (true) {
        bool moved =false;
        for (int v : tree[u]) {
            if (v == parent[u]) continue;
            if (subtree[v] > n / 2) {
                u = v;
                moved = true;
                break;
            }
        }
        if (moved) continue;

        if (parent[u] !=0 && n- subtree[u] > (n/2)) {
            u = parent[u];
            continue;
        }
        break;
    }

    cout << u << endl;

    return 0;
}