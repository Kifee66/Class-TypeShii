/*Write a program to input:
Full name
Registration number
Age
Course
Display them neatly formatted.*/
/*This is a one line comment
jsxjc*/
#include <iostream>
using namespace std;
main (){
    string name, regno , course;
    int age;
cout << "You are to give your Student details as instructed." << "\n";
cout << "Full name; ";
getline (cin,name);
cout << "Registration number; ";
cin >> regno;
cout << "Age; ";
cin >> age ;
cout << "Course;";
cin >> course;
cout << "These are your student details \n";
cout << "Name;"<<"\t" << name << "\n";
cout << "Reg no.;"<<"\t" << regno << "\n";
cout << "Age;"<<"\t" << age << "\n";
cout << "Course;"<<"\t" << course << "\n";

return 0;
}