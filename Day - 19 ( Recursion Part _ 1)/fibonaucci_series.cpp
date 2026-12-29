#include <iostream>
using namespace std;

int fibonaucci( int n ){
    if (n==0 || n==1){
        return n;
    }
   // cout << fibonaucci(n-1)<< endl;
   return fibonaucci(n-1) + fibonaucci(n-2 );
  

   
  
}

int main(){
   
   int n ;
   cout <<" enter no.  "<<endl;
   cin>> n;
   
   cout<<fibonaucci(n);
   return 0;

}