#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    string code;
    while (true) {
        cin >> code;
        if (code == "#") break;
        if (next_permutation(code.begin(), code.end())) {
            cout << code << "\n";
        }
        else {
            cout << "No Successor" << "\n";
        }
    }
    return 0;
}