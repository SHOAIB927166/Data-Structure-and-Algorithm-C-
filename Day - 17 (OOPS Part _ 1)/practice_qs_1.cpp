#include <iostream>
#include <string>
using namespace std;

class user {
 private :
 string Id;
 string password;
    public :
    string username;

    user(string Id){
        
        this->Id = Id;
    }
    //setter
    void setpassword(string password){
        this->password = password;
    }
    //getter
    string getpassword(){
        return password;
    }
    string getId(){
        return  this->Id;
    }

};

int main() {
    user user1("shoaib12");
    user1.setpassword("1234");
    cout << "User ID: " << user1.getId() << endl;
    cout << "Password: " << user1.getpassword() << endl;
    return 0;
}