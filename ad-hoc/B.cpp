#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;

    vector<int> time(N);
    vector<int> directions(N);
    for (int i = 0; i < N; i++) {
        cin >> time[i] >> directions[i];
    }

    int stop_time = 0;     
    int cur_dir = -1;

    int waiting = 0;
    int wait_dir = -1;

    for (int i = 0; i < N; i++) {
        int t = time[i];
        int d = directions[i];

        while (cur_dir != -1 && stop_time < t) {
            if (waiting > 0) {
                cur_dir = wait_dir;
                stop_time = stop_time + 10;
                waiting = 0;
                wait_dir = -1;
            } else {
                cur_dir = -1;
                break;
            }
        }

        if (cur_dir == -1) {
            cur_dir = d;
            stop_time = t + 10;
        } else {
            if (d == cur_dir) {
                stop_time = max(stop_time, t + 10);
            } else {
                waiting++;
                wait_dir = d;
            }
        }
    }

    if (waiting > 0) {
        stop_time += 10;
    }

    cout << stop_time << endl;
    return 0;
}