#include <bits/stdc++.h>
using namespace std;

#define int long long
void bfs(
    vector<vector<char>>& grid,
    int n,
    int m,
    pair<int,int> s,
    vector<vector<bool>>& mk,
    vector<vector<int>>& d,
    vector<vector<pair<int,int>>>& pai,
    vector<vector<char>>& movimento
) {
    queue<pair<int,int>> q;


    vector<int> di = {-1, 1, 0, 0};
    vector<int> dj = {0, 0, -1, 1};
    vector<char> dir = {'U', 'D', 'L', 'R'};

    d[s.first][s.second] = 0;
    mk[s.first][s.second] = true;
    q.push(s);

    while (!q.empty()) {
        auto [i,j] = q.front();
        q.pop();

        for (int k=0; k < 4; k++) {
            int ni = i + di[k];
            int nj = j + dj[k];

            if (ni < 0|| ni >=n || nj < 0 || nj >=m) continue;
            if (grid[ni][nj] == '#') continue;
            if (mk[ni][nj]) continue;

            mk[ni][nj] = true;
            d[ni][nj] = d[i][j] + 1;
            pai[ni][nj] = {i, j};
            movimento[ni][nj] = dir[k];
            q.push({ni, nj});
        }
    }
}

int32_t main() {
    int n,m;
    cin >> n >> m;
    vector<vector<char>> grid(n, vector<char>(m));

    pair<int,int> start, finish;

    for (int i=0; i < n; i++) {
        for (int j=0; j < m; j++) {
            cin >> grid[i][j];
            if (grid[i][j] == 'A') {
                start = {i,j};
            }

            if (grid[i][j] == 'B') {
                finish = {i,j};
            }
        }
    }

    vector<vector<bool>> mk(n,vector<bool>(m,false));
    vector<vector<int>> d(n, vector<int>(m, -1));
    vector<vector<pair<int,int>>> pai(n, vector<pair<int,int>>(m, {-1, -1}));
    vector<vector<char>> movimento(n, vector<char>(m));

    bfs(grid,n,m,start,mk,d,pai,movimento);

    if(!mk[finish.first][finish.second]) {
        cout << "NO\n";
        return 0;
    }

    cout << "YES\n";
    cout << d[finish.first][finish.second] << "\n";

    string cam;
    pair<int,int> actual = finish;

    while (actual != start) {
        int i = actual.first;
        int j = actual.second;

        cam.push_back(movimento[i][j]);

        actual = pai[i][j];
    }

    reverse(cam.begin(), cam.end());
    cout << cam << "\n";


    return 0;
}