#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

bool is_leap(int year) {
    if(year % 400 == 0) return true;
    if(year % 100 == 0) return false;
    return year % 4 == 0;
}

int count_days(int month, int year) {
    if (month == 0 || month == 2 || month == 4 || month == 6|| month == 7 || month == 9 || month == 11) return 31;
    else if (month == 3 || month == 5 || month == 8 || month == 10) return 30;
    else if (month == 1){
        if (is_leap(year)) return 29; else return 28;
    }
    return 0;

}

int main() {
    vector<string> months={"January", "February", "March", "April", "May", "June",
    "July", "August", "September", "October", "November", "December"};

    int T;
    cin >> T;

    for (int i=0; i<T; i++) {
        int to_add;
        string date;
        cin >> date;
        cin >> to_add;

        int pos1 = date.find('-');
        int pos2 = date.find('-', pos1+1);
        string year_string = date.substr(0, pos1);
        string month = date.substr(pos1+1, pos2-pos1-1);
        string day_string = date.substr(pos2+1);
        int year = stoi(year_string);
        int day = stoi(day_string);

        int month_index;
        for (int i=0; i<months.size();i++){
            if(month == months[i])  {month_index = i; break;}
        }

        while(to_add > 0) {
            int gap = count_days(month_index, year);
            int remains = gap - day;
            if (to_add <= remains) {
                day += to_add;
                to_add = 0;
            }
            else {
                // passou mes
                day=1;
                month_index++;
                to_add -= (remains+1);
                // passou ano
                if (month_index == 12) {
                    month_index = 0;
                    year++;
                }
            }
        }
        cout << "Case " << i+1 << ": " << year << "-" << months[month_index] << "-" << setw(2) << setfill('0') << day << "\n";
    }

    return 0;
}