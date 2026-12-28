#include <iostream>
using namespace std;

class Animal {
public:
    void sound() {
        cout << "Animal makes a sound" << endl;
    }
    virtual void hello() {
        cout << "Hello from Animal" << endl;
    }
};

class bird : public Animal {
public:
    void sound() {
        cout << "Bird chirps" << endl;
    }
      void hello() {
        cout << "Hello from Bird" << endl;
    }
};

int main(){
    bird b;
    Animal *a;
    a = &b;
    a->hello();
    
    return 0;
}