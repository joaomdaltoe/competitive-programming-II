#include <bits/stdc++.h>
using namespace std;
#define int long long
int n, m;
vector<string> grid;

int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

bool inside(int x, int y) {
    return x >= 0 && x < n && y >= 0 && y < m;
}
bool connected_after_removing(int rem_i, int rem_j) {
    int total = 0;

    pair<int, int> start = {-1, -1};

    // Conta quantos '#' sobram depois de remover (rem_i, rem_j)
    // e escolhe um ponto inicial para a BFS.
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '#' && !(i == rem_i && j == rem_j)) {
                total++;

                if (start.first == -1) {
                    start = {i, j};
                }
            }
        }
    }

    vector<vector<bool>> visited(n, vector<bool>(m, false));
    queue<pair<int, int>> q;

    q.push(start);
    visited[start.first][start.second] = true;

    int reached = 0;

    while (!q.empty()) {
    auto [x, y] = q.front();
    q.pop();

    reached++;

    for (int k = 0; k < 4; k++) {
        int nx = x + dx[k];
        int ny = y + dy[k];

        if (!inside(nx, ny)) continue;
        if (visited[nx][ny]) continue;
        if (grid[nx][ny] != '#') continue;
        if (nx == rem_i && ny == rem_j) continue;

        visited[nx][ny] = true;
        q.push({nx, ny});
    }
}

    return reached == total;
}

int32_t main() {

    cin >>n>>m;



    int num_hash=0;

    grid.resize(n);

    for (int i = 0; i < n; i++) {
        cin >> grid[i];

        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '#') {
                num_hash++;
            }
        }
    }

    if (num_hash <= 2) {
        cout << -1 << '\n';
        return 0;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '#') {
                if (!connected_after_removing(i, j)) {
                    cout << 1 << '\n';
                    return 0;
                }
            }
        }
    }

    cout << 2 << '\n';
    return 0;
}