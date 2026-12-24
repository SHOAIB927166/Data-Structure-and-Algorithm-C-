#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<string> names;
    cout << "Hello, World!" << endl;
    cout << "Enter your name: ";
    string name;
    cin >> name;
    names.push_back(name);
    cout << "Hello, " << names[0] << "!" << endl;

    return 0;
}
