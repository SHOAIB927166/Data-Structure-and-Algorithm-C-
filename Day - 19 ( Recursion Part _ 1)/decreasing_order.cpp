#include <iostream>
using namespace std;

int decrease(int n ){
    if (n==0){
        return 0 ;
    }
   // for decreasing
    //cout << n <<"  " ;
    decrease(n-1);
    //for increasing
     cout << n <<"  " ;
    return 0;
}

int main(){
   int n ;
   cout <<" enter no. "<<endl;
   cin>> n;
   decrease(n);
   return 0;

}