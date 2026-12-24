#include <iostream>
using namespace std;
void fast_exp(int num , int exp){
    int ans = 1;
    while (num > 0){
        int lastBit = exp &1;
        if (lastBit){
            ans = ans *num;
        }
        num = num * num;
        exp = exp >> 1;
    }
    cout << "The result of fast exponentiation is: " << ans << endl;
}
int main (){
    int num;
    cout << "Enter the base: ";
    cin >> num;
    int exp;
    cout << "Enter the exponent: ";
    cin >> exp;
    fast_exp(num, exp);
    return 0;
}