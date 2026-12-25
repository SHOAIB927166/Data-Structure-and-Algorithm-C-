#include <iostream> 
using namespace std;

void change_ith_bit(int num , int pos, int val){
    int mask = ~(1 << pos);
    num = num & mask;
    num = num | (val << pos);
    cout << "The number after updating the bit at position " << pos << " to " << val << " is: " << num << endl;
}
int main() {
    int num;
    cout << "Enter a number: ";
    cin >> num;
    int pos;
    cout << "Enter the position to update (0-based index): ";
    cin >> pos;
    int val;
    cout << "Enter the value to set (0 or 1): ";
    cin >> val;
    change_ith_bit(num, pos, val);
    return 0;
}