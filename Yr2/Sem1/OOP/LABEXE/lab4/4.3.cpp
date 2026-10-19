/*Lab 4.3: Error Handling
Prompt user for marks.
If marks < 0 or > 100, display error using cerr.*/
#include <iostream>
using namespace std;
main(){
    int marks;
    cout << "Input your marks";
    cin >> marks ;
    if (marks > 100 || marks < 0){
        cerr << "Invalid input. Input marks values between 0-100";
    }
    else {
        cout << "Valid mark inserted, Thank You.";
    }
 return 0;
}