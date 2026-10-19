/*Lab 4.2: Simple Billing System
Input:
Item name
Quantity
Price per item
Output:
Total cost*/
#include <iostream>
using namespace std;
main(){
    int quant,price,total;
    string name;
    cout << "Put in your Item Details to get the total price" << "\n";
    cout << "Item name" << "\n";
    getline (cin,name);
    cout << "Quantity of Items" << "\n";
    cin >> quant ;
    cout << "Price per item" << "\n"; 
    cin >> price ;
    total = quant * price;
    cout << "Total cost = "<< total;
    return 0; 
}
