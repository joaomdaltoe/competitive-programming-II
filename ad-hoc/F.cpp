#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

int decide(string m1, string m2) {
    if (m1 == m2) return 0;
    if ((m1 == "rock" && m2 == "scissors") ||
        (m1 == "scissors" && m2 == "paper") ||
        (m1 == "paper" && m2 == "rock")) return 1;
    return -1;
    
}
int main(){
    int n, k;
    bool first_case = true;

    while (true) {
        //cond parada
        cin >> n >> k;
        if (n==0){
            break;
        }
        //compoe vetores de w/l
        vector<int> w(n+1, 0);
        vector<int> l(n+1, 0);
        int ngames = k*n*(n-1)/2;

        if (!first_case) {
            cout << "\n";
        }
        first_case = false;

        for (int i=0; i < ngames; i++) {
            int p1, p2;
            string m1, m2;      

            cin >> p1 >> m1 >> p2 >> m2;

            int result ;
            result = decide(m1,m2);
            if (result == 1){
                w[p1]++;
                l[p2]++;
            }
            else if (result == -1){
                w[p2]++;
                l[p1]++;
            }
        }
        //decide %
        for (int i = 1; i <= n; i++) {
            int total = w[i] + l[i];
            if (total == 0) {
                cout << "-" << endl;
            } else {
                double wr = (double)w[i] / total;
                cout << fixed << setprecision(3) << wr << endl;
            }
        }
    }
    return 0;
}