#include <iostream>
using namespace std;

class Complex {
private:
    double real;
    double image;
public:
    Complex(double r , double i){
        real = r;
        image = i;
    }
    void display (){
        cout << real << " + " << image << "i" << endl;
    
    
    }
    //operator overloading for addition
    Complex operator + (Complex &c2){
        double resReal = this-> real + c2.real;
        double resImag = this-> image + c2.image;
        Complex c3(resReal, resImag);
        cout<< "add of complex numberis: "<<endl;
        c3.display();
        
    }
};

int main() {
    Complex c1(3.5, 2.5);
    c1.display(); // Displays the complex number
    Complex c2(2, 5);
    c2.display(); // Displays the complex number
    c1 + c2;

    return 0;
}
