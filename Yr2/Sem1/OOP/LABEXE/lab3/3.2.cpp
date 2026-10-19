/*
Lab 3.2: Data Type Size
Task: Write a program that prints the size of:
int
float
double
char */
#include <iostream>
using namespace std;
main(){

    cout << "Size of int " << sizeof(int) << "bytes" << "\n";
    cout << "Size of float " << sizeof(float) << "bytes" << "\n";
    cout << "Size of double " << sizeof(double) << "bytes" << "\n";
    cout << "Size of char " << sizeof(char) << "bytes" << "\n";
    cout << "Size of string " << sizeof(string) << "bytes" << "\n";
    return 0;
    
}
