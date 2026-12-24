#include <iostream>
using namespace std;

void count(int num ){
     int count = 0;
   
    while(num != 0){
        int mask = num & 1;
       
        
        if(mask == 1){
            count = count + 1;
        }
        num = num >> 1;
    }
    cout << "The number of set bits is: " << count << endl;
}
int main (){
    int num;
    cout << "Enter a number: ";
    cin >> num;
    
    count(num);
    return 0;
}