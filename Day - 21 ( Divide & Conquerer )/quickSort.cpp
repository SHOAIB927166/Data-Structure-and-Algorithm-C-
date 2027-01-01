#include <iostream>
#include <vector>
using namespace std;

void printArr( int arr[], int n){
    for ( int i = 0; i <= n -1; i++){
        cout << arr[i] <<" ";
    }
}
int partition(int arr[], int si , int ei){
    int i = si-1;
    int pivot = arr[ei];

    for (int j = si; j < ei; j++){
        if (arr[j] < pivot){
            i++;
            swap(arr[i],arr[j]);
        }
    }
    i++;
    swap(arr[i], arr[ei]);
    return i;

}
void quickSort(int *arr, int si , int ei ){
     if (si >= ei){
        return;
     }
    int pivotidx = partition(arr, si , ei);
     quickSort(arr, si , pivotidx - 1); // for left half
     quickSort(arr, pivotidx+1 , ei); // for right half

    

}



int main(){
    int arr[6] = {2,4,3,6,7,5};
    int n = 6;

    quickSort(arr,0,n-1);
    printArr(arr, n);
    return 0;

}