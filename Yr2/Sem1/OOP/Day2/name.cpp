#include <iostream> 
#include <string>
using namespace std;
int main(){
    int age;
    string name;
    getline(cin,name);
    cout <<"Enter your name;";
    cin >>name;
    cout << "Enter your age";
    cin >> age;
    cout <<"Your name ;" << name << endl; 
    cout <<"Your age ;" << age << endl;
return 0;
}