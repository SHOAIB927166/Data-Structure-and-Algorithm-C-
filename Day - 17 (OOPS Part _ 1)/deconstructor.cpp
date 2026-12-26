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
    ~Car(){
        cout << "Destructor is called for Car: " << endl;
        if (mileage != nullptr) {
            delete mileage;
            mileage = nullptr;
        }
    }
};
    int main(){
        Car c1("toyota", "camry");
        
        cout << c1.name <<endl;
        cout << c1.model <<endl;
        cout << *c1.mileage <<endl;
        return 0;
    }
