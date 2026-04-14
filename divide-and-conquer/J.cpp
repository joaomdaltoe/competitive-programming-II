#include <bits/stdc++.h>
using namespace std;

// Marcelo is always the first to play
// move consists of choosing one pair 
// of consecutive elements that are out of order in the 
// sequence, and swapping both element

//merge sort resolve

int merge_sort_count(vector<int>& P, int left, int right) {
    if (left >= right) return 0; //base case

    int mid = (left + right) / 2;
    int inversions = merge_sort_count(P, left, mid) + merge_sort_count(P, mid+1, right); //div em 2 e conta

    vector<int> temp(right - left + 1);
    int i = left, j = mid + 1, k = 0;

    while (i <= mid && j <= right) {
        if (P[i] <= P[j]) { //sen inv
            temp[k++] = P[i++];
        } else {
            temp[k++] = P[j++];
            inversions += (mid - i + 1);
        }
    }

    while (i <= mid) temp[k++] = P[i++];
    while (j <= right) temp[k++] = P[j++];

    for (int i = left; i <= right; i++) {
        P[i] = temp[i - left];
    }

    return inversions;
}

int main() {
    int N;
    while (cin >> N && N!=0) {
        vector<int> P(N);
        for (int i=0; i < N; i++) {
            cin >> P[i];
        }

        int inversions = merge_sort_count(P, 0, N - 1);
        if (inversions % 2 == 0) {
            cout << "Carlos\n";
        } else {
            cout << "Marcelo\n";
        }
    }



    return 0;
}