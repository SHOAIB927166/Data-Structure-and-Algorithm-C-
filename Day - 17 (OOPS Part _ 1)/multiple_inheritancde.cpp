#include <iostream>
#include <string>
using namespace std;

class Teacher {
    public:
    string subject;
    string salary;
};
class Student  {
    public:
    int rollno;
    string cgpa;
};

class TA : public Teacher, public Student {
    public :
    string name;
    
};
int main () {
    TA ta1;
    ta1.subject = "Math";
    ta1.salary = "5000";
    ta1.rollno = 101;
    ta1.cgpa = "3.5";

    cout << "Subject: " << ta1.subject << endl;
    cout << "Salary: " << ta1.salary << endl;
    cout << "Roll No: " << ta1.rollno << endl;
    cout << "CGPA: " << ta1.cgpa << endl;

    return 0;
}