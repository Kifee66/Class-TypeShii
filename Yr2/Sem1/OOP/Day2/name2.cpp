#include <iostream>
#include <string>
using namespace std;

int main() {
    string name;
    int age;
    float height;

    cout << "Enter full name: ";
    getline(cin, name);

    cout << "Enter age: ";
    cin >> age;

    cout << "Enter height (meters): ";
    cin >> height;

    cout << "\n--- User Profile ---\n";
    cout << "Name: " << "\t" << name << endl;
    cout << "Age: " << "\t" << age << endl;
    cout << "Height:" << "\t" << height << " m" << endl;

    return 0;
}