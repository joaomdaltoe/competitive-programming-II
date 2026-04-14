#include <bits/stdc++.h>
using namespace std;

double npv(double IRR, const vector<int>& CFs, int T) {
    double res = CFs[0];

    for (int i = 1; i <= T; i++) {
        res += CFs[i] / powl(1.0 + IRR, i);
    }

    return res;
}

int main() {
    int T;
    while(cin >> T && T!=0) {
        vector<int> CFs(T+1);
        for(int i=0; i<=T; i++) {
            cin >> CFs[i];
        }

        double low = -0.999999999;
        double high = 1000000000;

        double value_low = npv(low, CFs, T);
        double value_high = npv(high, CFs, T);

        if (value_low * value_high > 0) { //ambos pos ou ambos neg, sem IRR
            cout << "No\n";
            continue;
        }

        for (int i=0; i < 100; i++) {
            double mid = (high+low)/2;

            if (npv(mid, CFs, T) > 0) low = mid;
            else high=mid;
        }

        double ans = (low+high)/2;

        cout << fixed << setprecision(2) << ans << "\n";
    }
    return 0;
}