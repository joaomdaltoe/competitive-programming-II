#include <iostream>
#include <vector>
#include <string>
using namespace std;

int points (string x) {
    x = x.substr(0,1);
    for (string letter : {"A", "K", "Q", "J", "T"}) {
        if (letter == x) {
            return 10;
        }
    }
    int xa = stoi(x);
    return xa;
}
int main() {

    int N;
    cin >> N;

    for (int l = 0; l < N; l++) {
        vector<string>deck(52);
        for (int i=0; i < deck.size(); i++) {
            cin >> deck[i];
        }
        vector<string>hand(deck.begin() + 27, deck.end());
        deck.erase(deck.begin()+27,deck.end());

        int Y=0;
        for (int i=0;i<3;i++) {
            int X = points(deck.back());
            Y += X;
            deck.pop_back();
            for (int j=0; j < (10-X) ;j++) deck.pop_back();
        }
        for (int i=0;i<hand.size();i++) {
            deck.push_back(hand[i]);
        }


        cout << "Case " << l+1 << ": " << deck[Y-1] << endl;
    }
    return 0;
}