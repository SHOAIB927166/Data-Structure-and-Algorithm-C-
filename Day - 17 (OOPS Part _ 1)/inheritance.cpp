#include <iostream>
#include <string>
using namespace std;

class Animal {
    string color;
    public:
    void eat(){
        cout <<" they eat food"<<endl;

    }
    void breathe(){
        cout <<" they breathe oxygen"<<endl;
    }


};
class Mammal : public Animal {
    public:
    void walk(){
        cout <<" they walk"<<endl;
    }
};

class Dog : public Mammal {
    public:
    void bark(){
        cout <<" they bark"<<endl;
    }
};
int main() {
    Dog dog1;
    dog1.eat();
    dog1.breathe();
    dog1.bark();
    dog1.walk();
    return 0;
}