#include <bits/stdc++.h>
using namespace std;

vector<int> find_asterisks(const string& s) {
    vector<int> pos;
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == '*') pos.push_back(i);
    }
    return pos;
}

string fill(string s, const vector<int>& pos, int mask) {
    for (int i = 0; i < pos.size(); i++) {
            int bit = (mask >> i) & 1; //find if bit in mask is 1 or 0

            if (bit == 1) {
                s[pos[i]] = '1';
            } else {
                s[pos[i]] = '0';
            }
        }

        return s;
}

int mod_binary(const string& s, int mod) {
    int remainder = 0;

    for (char c : s) {
        int bit = c - '0';
        int doubled = remainder * 2;
        int new_value = doubled + bit;
        remainder = new_value % mod;
    }

    return remainder;
}

int main() {
    string M_line, N_line;
    cin >> M_line >> N_line;

    vector<int> starsM = find_asterisks(M_line);
    vector<int> starsN = find_asterisks(N_line);

    int limitBmaskN = 1 << starsN.size();
    int limitBmaskM = 1 << starsM.size();

    for (int bmaskN = 0; bmaskN < limitBmaskN; bmaskN++) {
        string N_full = fill(N_line, starsN, bmaskN);
        int divisor = stoi(N_full, nullptr, 2);

        if (divisor == 0) continue;

        for (int maskM = 0; maskM < limitBmaskM; maskM++) {
            string M_full = fill(M_line, starsM, maskM);

            if (mod_binary(M_full, divisor) == 0) {
                cout << M_full << '\n';
                return 0;
            }
        }
    }

    return 0;
}