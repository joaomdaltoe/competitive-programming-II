#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

int main(){
    while(true) {
        string entry;
        cin >> entry;
        if (entry == "0:00") break;

        size_t position = entry.find(":");
        string h = entry.substr(0,position);
        string m = entry.substr(position+1);
        int hn = stoi(h);
        int mn = stoi(m);


        double minute = (mn*6);
        double hour = ((hn%12)*30) + (mn*0.5);
        double res =abs(minute - hour);
        if (res > 180.0) {
                res = 360.0 - res;
            }
        cout << fixed << setprecision(3) << res << "\n";
        }
    return 0;
}