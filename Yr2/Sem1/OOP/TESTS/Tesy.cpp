#include <iostream>
using namespace std;

class Account {
  public:
    double balance = 0;

    void deposit(double amount) {
        balance = balance + amount;
    }

    void withdraw(double amount) {
        balance = balance - amount;
    }
};

int main() {
    Account acc;
    acc.deposit(1000);
    acc.deposit(500);
    acc.withdraw(200);
    cout << "Balance: " << acc.balance << endl;
    return 0;
}