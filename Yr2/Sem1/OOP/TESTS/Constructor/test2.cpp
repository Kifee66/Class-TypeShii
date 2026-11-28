#include <iostream>
#include <string>
using namespace std;

class Point {
  private:
    int x, y;
  public:
    Point(int a, int b) {        // only a 2-argument constructor
        x = a;
        y = b;
    }
void show() {
        cout << "The digits are " << x << " and " << y ;
    }
};

int main() {
    Point p1(3, 4);              // OK
    Point p2(4,6);                    // ERROR: no default constructor
    p1.show();
    return 0;
}