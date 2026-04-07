#include <bits/stdc++.h>
using namespace std;

string encrypted;
vector<pair<char,string>> letters; // (letra, codigo)
vector<string> answers;
string current;

void backtrack(int position) {
    if (position == encrypted.size()) {
        answers.push_back(current);
        return;
    }
    for (auto &t : letters) {
        char character = t.first;
        string code = t.second;

        if (position + code.size() <= encrypted.size() &&
            encrypted.substr(position, code.size()) == code) {
            current.push_back(character);
            backtrack(position + code.size());
            current.pop_back();
        }

        string zero = "0" + code;
        if (position + zero.size() <= encrypted.size() &&
            encrypted.substr(position, zero.size()) == zero) {
            current.push_back(character);
            backtrack(position + zero.size());
            current.pop_back();
        }
    }
}

int main() {
    int N;
    int tc=1;
    while(cin >> N && N!=0) {
        letters.clear();
        letters.resize(N);

        for (int i=0; i < N;i++) {
            cin >> letters[i].first >> letters[i].second;
        }

        cin >> encrypted;

        answers.clear();
        current.clear();

        sort(letters.begin(), letters.end());
        backtrack(0);
                                                                                                                                                           
        sort(answers.begin(), answers.end());
        answers.erase(unique(answers.begin(), answers.end()), answers.end());

        cout << "Case #" << tc << "\n";
        int passes_100 = min(100, (int)answers.size());
        for (int i=0; i < passes_100; i++) {
            cout << answers[i]<<"\n";
        }
        cout << "\n";
        tc++;
    }
    return 0;
}