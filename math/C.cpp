#include <bits/stdc++.h> 
using namespace std;
#define int long long
// Function for extended Euclidean Algorithm 
int gcdExtended(int a, int b, int &x, int &y) {

    // Base Case 
    if (a == 0)  { 
        x = 0; 
        y = 1; 
        return b; 
    } 

    int x1, y1; 
    int gcd = gcdExtended(b%a, a, x1, y1); 

    // Update x and y using results of 
    // recursive call 
    x = y1 - (b/a) * x1; 
    y = x1; 
    return gcd; 
} 

int findGCD(int a, int b) {

    int x = 1, y = 1;
    return gcdExtended(a, b, x, y);
}

int floor_div(int a, int b) {
    if (a >= 0) return a / b;
    return -((-a + b - 1) / b);
}

int ceil_div(int a, int b) {
    if (a >= 0) return (a + b - 1) / b;
    return -((-a) / b);
}

int32_t main()  { 
    int n; 
    while(cin >> n && n!=0) {
        int c1, n1; cin>>c1>>n1;
        int c2, n2; cin>>c2>>n2;
    
        int x,y;
        int g = gcdExtended(n1,n2,x,y);
        if (n%g == 0) {
            long long mult = n / g;

            x *= mult;
            y *= mult;

            long long a = n1 / g;
            long long b = n2 / g;

            long long lo = ceil_div(-x, b);
            long long hi = floor_div(y, a);

            if (lo > hi) {
                cout << "failed\n";
            } else {
                long long delta = c1 * b - c2 * a;

                long long t;
                if (delta > 0) t = lo;
                else t = hi;

                long long m1 = x + b * t;
                long long m2 = y - a * t;

                cout << m1 << " " << m2 << "\n";
            }
        } else {
            cout << "failed" << endl;
        }
    }
    return 0; 
}