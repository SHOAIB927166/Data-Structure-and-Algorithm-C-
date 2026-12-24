#include <iostream>
#include <vector>
using namespace std;

vector <int> pairSum(vector< int> arr, int targeted){
    int st = 0;
    int end = arr.size() - 1;

    vector <int> ans;
    int currSum = 0;
    while (st < end) {
        currSum = arr[st] + arr[end];
        if (currSum == targeted ){
            ans.push_back(st);
            ans.push_back(end);
            return ans;
        } else if (currSum < targeted){
            st++;
        }else{
            end--;
        }
     



        }
        return ans;
} 

int main () {
    vector <int> arr = {1, 2, 3, 4, 6};
    int targeted = 6;   
    vector <int> ans = pairSum(arr, targeted);
    cout << ans[0] << " , " << ans[1] << endl;
    return 0;
}