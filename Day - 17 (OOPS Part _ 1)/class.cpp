#include <iostream>
using namespace std;

class Student {
    public:
     string name;
     int age;
 
     void getDetails() {
         cout << "Name: " << name << endl;
         cout << "Age: " << age << endl;
     }
    };

int main() {
    Student student;
    cout << "Enter name: ";
    cin >> student.name;
    cout << "Enter age: ";
    cin >> student.age;
    student.getDetails();
    return 0;
}