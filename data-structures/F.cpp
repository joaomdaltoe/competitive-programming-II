#include <iostream>
#include <algorithm>
#include <vector>
#include <map>

using namespace std;

int main() {

    int n;
    while (true) {
        cin >> n;
        if (n==0) break;
        map<vector<int>, int> frequency;
        
    for (int s=0; s < n; s++) {
        vector<int> courses(5);
        for (int i=0; i < 5;i++) {
            cin >> courses[i]; 
        }
        sort(courses.begin(),courses.end());
        frequency[courses]++;
    }
    int max=1;
        for (auto par : frequency) {
            if (par.second > max) {
                max = par.second;
            }
        }
    int total=0;
        for (auto par : frequency) {
            if (par.second == max) {
                total+=par.second;
            }
        }
            cout << total << "\n";
    }
    return 0;
}