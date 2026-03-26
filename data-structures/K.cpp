#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int t;
    cin >> t;
    
    while (t--) {
        string s;
        cin >> s;
        int n = s.length();

        int l1 = 1, r1 = n; // substring toda

        int first_zero=-1; // encontrar primeiro 0
        for (int j=0; j < n; j++) {
            if (s[j] == '0') { 
                first_zero=j;
                break;
            }
        }
        if (first_zero == -1) {
            cout << l1 << " " << r1 << " " << 1 << " " << 1 << "\n";
            continue;
        }

        int substring_size = n - first_zero;

        string max_xor ="";
        int best_substring=0;

        for (int j=0; j <= first_zero; j++) {
            string xor_atual ="";

            for (int k=0; k < substring_size; k++) {

                if (s[first_zero + k] == s[j+k]) xor_atual+='0';
                else xor_atual +='1';
            }
        

            if (xor_atual > max_xor) {
                max_xor = xor_atual;
                best_substring = j;
            }
        }
        int l2 = best_substring + 1; 
        int r2 = best_substring + substring_size;

        cout << l1 << " " << r1 << " " << l2 << " " << r2 << "\n";
    }
    
    return 0;
}