#include <bits/stdc++.h>
using namespace std;
#define int long long

// B - Challenging Hike - Problema C da Regional-2023 - Significado de DFS

// Note que a pilha de uma DFS vai acabar contendo todas as possibilidades pedidas pelo problema
// Para cada possível estado da pilha, é preciso identificar a LIS ("Longest Increasing Subsequence") associada
// Para quem ainda não conhece, uma boa referência para o LIS é:
// https://noic.com.br/materiais-informatica/curso/lis/metodo-1/ 

vector<vector<int>> adjs;
vector<int> values;
vector<int> lis;
vector<int> ans;

void dfs(int u, int pai) {
    int x = values[u];

    auto it = lower_bound(lis.begin(), lis.end(), x);
    int pos = it - lis.begin();

    bool added = false;
    int ov = -1;

    if (it == lis.end()) { // x maior q lis, entra
        lis.push_back(x);
        added = true;
    } else { // x entra no meio da lis
        ov = lis[pos];
        lis[pos] = x;
    }

    ans[u] = lis.size();

    for (int v : adjs[u]) {
        if (v == pai) continue;
        dfs(v, u);
    }

    // undo
    if (added) {
        lis.pop_back();
    } else {
        lis[pos] = ov;
    }
}

int32_t main() {
    int N ;cin >> N;

    adjs.resize(N+1);
    values.resize(N+1);
    ans.resize(N+1);

    for (int i=2; i <= N; i++) {
        int u;
        cin >> u;

        adjs[i].push_back(u);
        adjs[u].push_back(i);
    }

    for (int i=1; i <= N; i++) {
        cin >> values[i];
    }

    dfs(1,0);

    for (int i=2; i <= N; i++) {
        cout << ans[i] << " ";
    }
    cout << "\n";

    return 0;
}