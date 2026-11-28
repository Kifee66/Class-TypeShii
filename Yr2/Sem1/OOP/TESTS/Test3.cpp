#include <iostream>
using namespace std;

class Counter {
  private:
    int count = 0;              // hidden from main

  public:
    void increment() {
        count = count + 1;      // allowed: method of the same class
    }

    void reset() {
        count = 0;
    }

    void show() {
        cout << "Count: " << count << endl;
    }
};

int main() {
    Counter c;
    c.increment();
    c.increment();
    c.increment();
    c.show();

    c.reset();
    c.show();
    return 0;
}