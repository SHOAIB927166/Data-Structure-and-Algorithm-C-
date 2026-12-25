#include <iostream>
using namespace std;

int main() {
    int num;
    cout << "Enter a number: ";
    cin >> num;
    int pos;
    cout << "Enter the position to check (0-based index): ";
    cin >> pos;
    int mask;
    mask = ~(1 << pos);
   cout << "The number with the bit at position " << pos << " cleared is: " << (num & mask) << endl;
    return 0;
}