#include <iostream>
#include <string>
using namespace std;

class Product {
  public:
    string name = "";
    double price = 0;
    int quantity = 0;

    double stockValue() {
        return price * quantity;
    }
};

int main() {
    Product shop[3];                      // array of 3 Product objects

    shop[0].name = "Sugar 2kg";  shop[0].price = 320.5;  shop[0].quantity = 40;
    shop[1].name = "Rice 2kg";   shop[1].price = 450;    shop[1].quantity = 25;
    shop[2].name = "Milk 500ml"; shop[2].price = 65;     shop[2].quantity = 100;

    double total = 0;
    int dearest = 0;                      // index of the most expensive product

    for (int i = 0; i < 3; i++) {
        cout << shop[i].name << ": KES " << shop[i].stockValue() << endl;
        total += shop[i].stockValue();

        if (shop[i].price > shop[dearest].price) {
            dearest = i;
        }
    }

    cout << "Total stock value: KES " << total << endl;
    cout << "Most expensive item: " << shop[dearest].name << endl;
    return 0;
}