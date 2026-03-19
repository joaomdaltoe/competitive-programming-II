#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool is_anagram(string s1, string s2) {
    if (s1 == s2) return false;
    s1.erase(remove(s1.begin(), s1.end(), ' '), s1.end());
    s2.erase(remove(s2.begin(), s2.end(), ' '), s2.end());

    sort(s1.begin(), s1.end());
    sort(s2.begin(), s2.end());
    
    //if (s1 == s2) return true; else return false;
    return (s1 == s2);

}

int main() {
    int A;
    cin >> A;

    string line;

    // lê a linha em branco depois do número de casos
    getline(cin, line);
    getline(cin, line);

    for (int i = 0; i < A; i++) {
        vector<string> phrases;

        while (getline(cin, line)) {
            if (line.empty()) break;
            phrases.push_back(line);
        }

        sort(phrases.begin(), phrases.end());
        for (int j=0; j < phrases.size(); j++) {
            for (int k=j; k < phrases.size();k++){
                if (is_anagram(phrases[j], phrases[k])) {
                    cout << phrases[j] << " = " << phrases[k] << "\n";
                }
            }
        }
        //fim palavras
        if (i != A - 1) cout << "\n";

        }
    return 0;

    }
