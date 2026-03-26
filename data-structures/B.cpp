#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
void insertSorted(vector<int>& vec, int& data) {
    auto pos = lower_bound(vec.begin(), vec.end(), data);
    vec.insert(pos, data);
}

int main() {
    vector<int> numbers;
    int number;
    while(cin >>number) {
        int median;
        insertSorted(numbers, number);
        if (numbers.size()%2==0) {
            median = (numbers[(numbers.size()/2)] + numbers[((numbers.size())/2) - 1])/2;
        }
        else {
            median = numbers[(numbers.size()/2)];
        }
        cout << median << "\n";
    }
    return 0;
}