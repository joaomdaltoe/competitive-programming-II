#include <iostream>
#include <iomanip>

using namespace std;

int main(){
    int t, C, d;
    float result;
    cin >> t;
    for (int i=0;i<t;i++){
        cin >> C >> d;
        result = (C + d/1.8);
            cout << "Case " <<i+1<<": "<< fixed << setprecision(2) << result << endl;
    }
    return 0;
}
