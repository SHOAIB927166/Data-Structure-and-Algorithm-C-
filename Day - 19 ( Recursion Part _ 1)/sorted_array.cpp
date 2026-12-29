#include <iostream>
using namespace std;

bool isSorted(int *arr, int n , int i =0 ){
     if(i == n-1){
    return true;
   }

   if (arr[i] > arr[i+1]){
    return false;
   }
   return isSorted(arr , n, i+1);
 
} 
  


int main(){
    
   int arr[6] = { 1,2,3,4,9,5} ;
  
   cout<<isSorted(arr,6);
   return 0;

}