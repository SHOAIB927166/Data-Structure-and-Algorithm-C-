#include <iostream>
using namespace std;

void increase(int n , int y){
    if (n== y +1){
        return;
    }
   
    cout << n <<"  " ;
    increase(n+1, y);
   // return 0;
}

int main(){
   int n ;
   cout <<" enter no. of starting "<<endl;
   cin>> n;
    int y ;
   cout <<" enter no. of ending "<<endl;
   cin>> y;
   increase(n,y);
   return 0;

}