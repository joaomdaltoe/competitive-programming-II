#include <bits/stdc++.h>
using namespace std;

int main() {
    int N; cin>>N;
    vector<pair<int,int>> cows(N);
    for (int i = 0; i < N; i++) {
        int g, d;
        cin >> g >> d;
        cows[i] = {d, g};
    }

    sort(cows.begin(),cows.end());

    priority_queue<int, vector<int>, greater<int>> min_heap;
    int extracted = 0;

    for (auto cow : cows) {
        min_heap.push(cow.second);
        extracted += cow.second;

        if (min_heap.size() > cow.first) {
            extracted -= min_heap.top();
            min_heap.pop();
        }
    }

    cout << extracted << endl;
    
    return 0;
}