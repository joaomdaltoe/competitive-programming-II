#include <iostream>
#include <vector>
using namespace std;

void draw_card(vector<int>& deck, int card) {
    for (int i = 0; i < (int)deck.size(); i++) {
        if (deck[i] == card) {
            deck.erase(deck.begin() + i);
            return;
        }
    }
}
int points(int x) {
    return min(x, 10);
}

int main() {
    vector<int>deck(52);
    for (int i=0; i < deck.size(); i++) {
        deck[i] = (i % 13) + 1;
    }

    int N, j1, j2, m1, m2;
    cin >> N;
    cin >> j1 >> j2;
    cin >> m1 >> m2;

    vector<int> common_cards(N);
    for (int i=0;i < N; i++) {
        cin >> common_cards[i];
    }

    draw_card(deck, j1);
    draw_card(deck, j2);
    draw_card(deck, m1);
    draw_card(deck, m2);
    for (int x : common_cards) {
        draw_card(deck, x);
    }

    int counterm= points(m1) + points(m2);
    int counterj= points(j1) + points(j2);
    for (int x : common_cards) {
        counterm += points(x);
        counterj += points(x);
    }
    int ans = -1;

    for (int i=0; i < 13; i++) {
        bool exists=false;
        for (int card : deck) {
            if (card == i) {
                exists=true;
                break;
            }
        }

        if (!exists) continue;

        int p = points(i);

        bool mary_wins =
            (counterm + p == 23) ||
            (counterj + p > 23 && counterm + p <= 23);

        if (mary_wins) {
            ans = i;
            break;
        }
    }

    cout <<  ans << endl;
    return 0;
}