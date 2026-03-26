#include <iostream>
#include <algorithm>
#include <vector>
#include <map>

using namespace std;

struct Contestant {
    int id = 0;
    int solved = 0;
    int penalty = 0;
    bool participated = false;
    vector<bool> solved_problem = vector<bool>(10, false);
    vector<int> wrong_attempts = vector<int>(10, 0);
};

bool compare(const Contestant& a, const Contestant& b) {
    if (a.solved != b.solved) return a.solved > b.solved;
    if (a.penalty != b.penalty) return a.penalty < b.penalty;
    return a.id < b.id;
}

int main() {
    int tc;
    cin >>tc;

    while (cin.peek() == '\n') cin.get();

    for(auto i=0; i < tc;i++) {
        int contestant_id, problem_id, time;
        char answer;
        vector<Contestant> contestants(101);
        while (cin >> contestant_id >> problem_id >> time >> answer) {
            contestants[contestant_id].id = contestant_id;
            contestants[contestant_id].participated = true;
            if (answer == 'I') {
                if (!contestants[contestant_id].solved_problem[problem_id]) {
                    contestants[contestant_id].wrong_attempts[problem_id]++;
                }
            }
            else if (answer == 'C') {
                if (!contestants[contestant_id].solved_problem[problem_id]) {
                    contestants[contestant_id].solved_problem[problem_id] = true;
                    contestants[contestant_id].solved++;
                    contestants[contestant_id].penalty += time + contestants[contestant_id].wrong_attempts[problem_id] * 20;
                }
            }
                    // verifica se acabou o caso atual
            if (cin.peek() == '\n') {
                cin.get(); // consome o \n da linha atual

                if (cin.peek() == '\n') {
                    cin.get(); // consome a linha em branco
                    break;     // fim deste caso
                }
            }
        }
        vector<Contestant> ranking;
        for (int j = 1; j <= 100; j++) {
            if (contestants[j].participated) {
                ranking.push_back(contestants[j]);
            }
        }
        sort(ranking.begin(),ranking.end(), compare);
        for (auto contestant : ranking) {
            cout << contestant.id << " " << contestant.solved << " " << contestant.penalty << "\n";
        }
        if (i != tc - 1) cout << "\n";
    }
    return 0;
}