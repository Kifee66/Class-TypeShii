#include <iostream>
#include <string>
using namespace std;

class Car {
  private:
    string brand;
    int year;

  public:
    Car() {                       // default constructor
        brand = "Unknown";
        year = 2000;
        cout << "Default constructor called" << endl;
    }

    void display() const {
        cout << brand << " (" << year << ")" << endl;
    }
};

int main() {
    Car c1;                       // default constructor runs
    Car c2;                       // runs again for c2
    c1.display();
    c2.display();
    return 0;
}
