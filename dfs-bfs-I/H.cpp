#include <bits/stdc++.h>
using namespace std;


// possible to reach police station from every city at
//  most D kilometers being traveled

#define int long long

void bfs(
    vector<vector<pair<int,int>>> &adjs,
    vector<int> &stations,
    vector<bool> &mk,
    vector<int> &dist,
    vector<bool> &used
) {
    queue<int> q;

    for (int s : stations) {
        dist[s] = 0;
        mk[s] = true;
        q.push(s);
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (auto [v,id] : adjs[u]) {
            if (!mk[v]) {
                dist[v] = dist[u] +1;
                used[id] = true;
                mk[v] = true;
                q.push(v);
            }
        }
    }
}

int32_t main() {
    int n,k,d;
    cin >> n >> k >> d;

    vector<int> stations;
    vector<bool> has_station(n+1, false);
    vector<vector<pair<int,int>>> adjs(n+1); // {neighbor, road index}
    vector<bool> mk (n+1, false);
    vector<int> dist (n+1, LLONG_MAX);
    vector<bool> used (n, false);

    for (int i=0; i < k; i++) {
        int x; cin >>x;
        if (!has_station[x]) {
            has_station[x] = true;
            stations.push_back(x);
        }
    }

    for (int i=1; i <=n-1;i++) {
        int u,v;
        cin >> u >> v;
        adjs[u].push_back({v,i});
        adjs[v].push_back({u,i});
    }

    bfs(adjs,stations,mk,dist,used);

    vector<int> ans;

    for (int i = 1; i <= n - 1; i++) {
        if (!used[i]) {
            ans.push_back(i);
        }
    }

    cout << ans.size()<< "\n";

    for (int id : ans) {
        cout << id << ' ';
    }
    cout <<"\n";

    return 0;
}