#include <iostream>
using namespace std;

void check_power(int num){
    int prev_num = num -1;
    if ((num & prev_num) == 0){
        cout << num << " is a power of 2." << endl;
    }else{
        cout << num << " is not a power of 2." << endl;
    }
}
int main() {
    int num;
    cout << "Enter a number: ";
    cin >> num;
    check_power(num);
    return 0;
}