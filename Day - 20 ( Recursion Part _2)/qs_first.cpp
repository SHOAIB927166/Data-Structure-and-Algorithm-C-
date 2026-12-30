#include <iostream>
using namespace std;

int binarySearch(int arr[],  int n,  int left ,int right ,int target ) {
     
    if (left > right) {
        return -1;
    }

    int mid = left + (right - left) / 2;

    if (arr[mid] == target) {
        return mid;
    } else if (target < arr[mid]) {
        return binarySearch(arr,n, left, mid - 1, target);
    } else {
        return binarySearch(arr,n, mid + 1, right, target);
    }
}
    


int main(){
    int arr[6] = {1,2,3,4,5,6};
    int target;
    
    cout<< binarySearch(arr,  6, 0, 5,3);
    return 0;
}