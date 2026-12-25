#include <iostream>
using namespace std;

void clear(int num , int count){
    int  mask = (~0 << count);
    num = num & mask;
    cout << "The number after clearing the last " << count << " bits is: " << num << endl;

}
int main (){
    int num;
    cout << "Enter a number: ";
    cin >> num;
    int count;
    cout << "Enter the number of bits to clear from the right: ";
    cin >> count;
    clear(num, count);
    return 0;
}