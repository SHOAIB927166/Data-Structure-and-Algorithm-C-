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
    mask = 1 << pos;
    if (num & mask) {
        cout << "The bit at position " << pos << " is set (1)." << endl;
    } else {
        cout << "The bit at position " << pos << " is not set (0)." << endl;
    }
     
    return 0;
}