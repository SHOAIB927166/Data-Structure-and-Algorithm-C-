#include <iostream>
using namespace std;

class Animal {
public:
    void sound() {
        cout << "Animal makes a sound" << endl;
    }
};

class bird : public Animal {
public:
    void sound() {
        cout << "Bird chirps" << endl;
    }
};

int main(){
    bird b;
    b.sound();
    return 0;
}