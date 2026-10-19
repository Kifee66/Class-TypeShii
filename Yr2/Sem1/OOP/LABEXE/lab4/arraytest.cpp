
#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int marks[2][3];

    cout << "Enter marks for each student\n";
    cout << "Subjects: Maths, English, Kiswahili\n\n";

    // Input marks
    for (int i = 0; i < 2; i++) {
        cout << "Student " << i + 1 << ":\n";

        for (int j = 0; j < 3; j++) {
            cout << "Enter subject " << j + 1 << " mark: ";
            cin >> marks[i][j];
        }

        cout << endl;
    }

    // Display table
    cout << left << setw(12) << "Student"
         << setw(10) << "Maths"
         << setw(10) << "English"
         << setw(12) << "Kiswahili" << '\n';

    cout << string(44, '-') << '\n';

    for (int i = 0; i < 2; i++) {
        cout << left << setw(12) << ("Student " + to_string(i + 1));

        for (int j = 0; j < 3; j++) {
            cout << setw(10) << marks[i][j];
        }

        cout << '\n';
    }

    return 0;
}
