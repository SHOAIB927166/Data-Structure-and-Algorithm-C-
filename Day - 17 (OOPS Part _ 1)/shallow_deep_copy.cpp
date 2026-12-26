#include <iostream>
#include <string>
using namespace std;

class Car {
    public :
    string name;
    string model;
    int *mileage;

    Car (string name, string model){
        this->name = name;
        this->model = model;
        mileage = new int;
        *mileage = 12;
    }
};
    int main(){
        Car c1("toyota", "camry");
        Car c2(c1);
        cout << c2.name <<endl;
        cout << c2.model <<endl;
        cout << *c2.mileage <<endl;
        return 0;
    }

