#include <iostream>
using namespace std;

int first(int n , int *arr ,int size, int i =0){
    if(i >= size){
        return -1;
    }
    
    if ( arr[i] == n){
        return i;
    }
    return first(n, arr,size, i+1);
  

   
  
}

int main(){
   int arr[5] = { 1, 3 ,4 ,4 ,5};
   int n ;
   cout <<" enter no. of starting "<<endl;
   cin>> n;
   cout << first(n, arr, 5);
   
   return 0;

}