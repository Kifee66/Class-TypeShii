#include <iostream>
using namespace std;
int main(){
    string name,course,inst;
    cout << "Write your name ";
    getline(cin, name);
    cout << "Write your course " ;
    getline(cin, course);
    cout << "Write your Institute ";
   getline(cin, inst);
    cout << "Your name is : " << name << "\n" << "Your course : " << course << "\n" << "Your institution : " << inst <<"\n" ;
    return 0 ;

}