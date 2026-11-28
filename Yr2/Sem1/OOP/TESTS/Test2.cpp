#include <iostream>
#include <string>
using namespace std;

class Student {
  public:
    string name = "";
    int marks = 0;
};

int main() {
    const int N = 3;
    Student cls[N];

    for (int i = 0; i < N; i++) {
        cout << "Name of student " << i + 1 << ": ";
        cin >> cls[i].name;
        cout << "Marks: ";
        cin >> cls[i].marks;
    }

    cout << "\nStudents who passed (40 and above):" << endl;
    for (int i = 0; i < N; i++) {
        if (cls[i].marks >= 40) {
            cout << cls[i].name << " - " << cls[i].marks << endl;
        }
    }
    return 0;
}
