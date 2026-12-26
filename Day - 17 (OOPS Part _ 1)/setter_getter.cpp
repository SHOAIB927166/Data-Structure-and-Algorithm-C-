#include <iostream> 
using namespace std;

class Student {
    private:
        string name;
            int age;
    public:
        

    //setter
    void setName(string n) {
        name = n;
    }

    void setAge(int a) {
        age = a;
    }

    //getter
    string getName() {
        return name;
    }

    int getAge() {
        return age;
    }
};

int main() {
    Student student;
    string name;
    int age;

    cout << "Enter name: ";
    cin >> name;
    student.setName(name);

    cout << "Enter age: ";
    cin >> age;
    student.setAge(age);

    cout << "Name: " << student.getName() << endl;
    cout << "Age: " << student.getAge() << endl;

    return 0;
}