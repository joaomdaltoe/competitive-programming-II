#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    while(n--) {
        
        int A,B,C;
        cin >> A >> B >> C;

        bool found=false;

        int limit = sqrt(C); //pela eq 3 vemos isso

        for (int x=-limit; x <= limit; x++) {
            for (int y=x+1; y <= limit; y++) { // x < y

                int z = A-x-y;

                if (z<=y) continue;
                if (x * y * z != B) continue;
                if (x * x + y * y + z * z != C) continue;
                    cout << x << " " << y << " " << z << "\n";
                    found = true;
                    break;
            }
            if (found) break;
        }
        if (!found) cout << "No solution." << "\n";
    }

    return 0;   
}