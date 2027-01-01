#include <iostream>
#include <vector>
using namespace std;

void merge(int *arr, int si , int mid, int ei){
    vector <int> temp ;
    int i = si;
    int j = mid +1;

    while ( i <= mid && j <= ei){
        if (arr[i] < arr[j]){
            temp.push_back(arr[i++]);
        }else{
            temp.push_back(arr[j++]);
        }
}
    while (i <= mid ){
        temp.push_back(arr[i++]);
    }
    while (j <= ei){
        temp.push_back(arr[j++]);
    }
    //for copying the temp into the original array
    int x = 0;
    for( int idx = si ; idx <= ei ; idx++){
        arr[idx] = temp[x++];
    }

}
void mergeSort(int *arr, int si , int ei ){
     if (si >= ei){
        return;
     }
     int mid = (si + (ei - si)/2);
     mergeSort(arr, si , mid); // for left half
     mergeSort(arr, mid +1 , ei); // for right half

     merge(arr , si , mid, ei);

}

void printArr( int arr[], int n){
    for ( int i = 0; i <= n -1; i++){
        cout << arr[i] <<" ";
    }
}
int main(){
    int arr[6] = {2,4,3,6,7,5};
    int n = 6;

    mergeSort(arr,0,n-1);
    printArr(arr, n);
    return 0;

}