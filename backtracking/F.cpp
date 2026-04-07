#include <bits/stdc++.h>
using namespace std;

vector<int> inputRow(8);
bool rowUsed[8];

vector<int> placed(8);
bool diag1[15];
bool diag2[15];

int best;

void backtrack(int col) {
    if (col == 8) {
        int moves = 0;
        for (int i = 0; i < 8; i++) {
            if (placed[i] != inputRow[i]) moves++;
        }
        best = min(best, moves);
        return;
    }

    for (int row = 0; row < 8; row++) {
        //check attacked queens or visited cel
        if (rowUsed[row]) continue;
        if (diag1[row - col + 7]) continue;
        if (diag2[row + col]) continue;
        //if not, visit cel and mark diagonals
        rowUsed[row] = true;
        diag1[row - col + 7] = true;
        diag2[row + col] = true;
        placed[col] = row;
        //explore
        backtrack(col + 1);
        //undo
        rowUsed[row] = false;
        diag1[row - col + 7] = false;
        diag2[row + col] = false;
    }
}

int main() {
    int tc=1;

    while(true) {
    for (int i=0; i < 8; i++) {
        if(!(cin >> inputRow[i])) return 0;
        inputRow[i]--;
    }
    best=8;
    backtrack(0);
    cout << "Case "<<tc<<": "<<best <<"\n";
    tc++;
    }
}