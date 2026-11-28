#include <iostream>
using namespace std;

class Rectangle {
  public:
    double length = 0;
    double width = 0;

    double area();
    bool isSquare();
    void report();
};

double Rectangle::area() {
    return length * width;
}

bool Rectangle::isSquare() {
    return length == width;
}

void Rectangle::report() {
    cout << length << " x " << width << ", area " << area();   // calls area()
    if (isSquare()) {                                          // calls isSquare()
        cout << " (square)";
    }
    cout << endl;
}

int main() {
    Rectangle a;
    a.length = 4;
    a.width = 4;

    Rectangle b;
    b.length = 6;
    b.width = 2;

    a.report();
    b.report();
    return 0;
}