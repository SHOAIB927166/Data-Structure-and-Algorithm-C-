#include <iostream>
#include <string>
using namespace std;

class Car {
string name ;
string model ;
 public :
  Car ( string name, string model ) {
    cout<< "constructor is called" << endl;
    this->name = name;
    this->model = model;
    cout << "Car name: " << this->name << endl;
    cout << "Car model: " << this->model << endl;
  }

};
int main() {
  Car car1("Toyota", "Camry");
  return 0;
}