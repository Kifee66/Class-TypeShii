
#include <iostream>
using namespace std;

class BankAccount {
  private:
    double balance = 0;                  // hidden

  public:
    bool deposit(double amount) {
        if (amount <= 0) {
            return false;                // refuse invalid deposits
        }
        balance = balance + amount;
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) {
            return false;                // refuse: would break the rule
        }
        balance = balance - amount;
        return true;
    }

    double getBalance() {
        return balance;
    }
};

int main() {
    BankAccount acc;

    acc.deposit(1000);

    if (!acc.deposit(-300)) {
        cout << "Deposit of -300 refused" << endl;
    }
    if (!acc.withdraw(5000)) {
        cout << "Withdrawal of 5000 refused" << endl;
    }

    acc.withdraw(400);
    cout << "Balance: " << acc.getBalance() << endl;

    // acc.balance = -5000;              // error: 'balance' is private
    return 0;
}
