#include <iostream>
using namespace std;

void binary(int n , string  ans,  int lastPlace ){
   
    if(n==0){
        cout<< ans << endl;
        return;
    }
    if (lastPlace == 0){
        binary(n-1, ans + '0',0 );
        binary(n-1, ans + '1' ,1);
    }else{
        binary(n-1, ans + '0',0 );
    }
}
int main(){
    string ans = "";
    int lastplace ;
    binary(3,ans, 0);
    return 0;
}