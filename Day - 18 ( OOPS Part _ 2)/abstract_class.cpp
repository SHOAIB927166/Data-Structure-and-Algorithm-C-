#include <iostream>
using namespace std;

class Shape {
public:
    virtual void draw() = 0; // Pure virtual function

};
class Circle : public Shape {
public:
    void draw() {
        cout << "Drawing Circle" << endl;
    }
};
class Square : public Shape {
public:
    void draw() {
        cout << "Drawing Square" << endl;
    }
};

int main() {
    Circle c1;
    Square s1;

    c1.draw();
    s1.draw();
    return 0;
}