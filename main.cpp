#include <iostream>        // console I/O (cin, cout)
using namespace std;       // save typing std::

/* ========== DATA MODEL ========== */
class Student {
public:
    string Name;               // student’s first name
    int Age{};                 // age in years
    char Gender{};             // 'm' or 'f' (single character)
    float ProgrammingGrade{};  // 0-10 or any float mark
};

/* ---------- Pretty-print every student in the array ---------- */
void printStudents(Student* students, int size) {
    for (int i = 0; i < size; i++) {
        cout << "STUDENT " << i + 1 << "\t"           // human-friendly index
             << students[i].Name << "\t"
             << students[i].Age << "\t"
             << students[i].Gender << "\t"
             << students[i].ProgrammingGrade << "\n";
    }
}

/* ================== MAIN PROGRAM ================== */
int main() {
    /* ---- 1. Ask how many students we want ---- */
    int size;
    cout << "Number of students: ";
    cin >> size;

    /* ---- 2. Allocate dynamic array ---- */
    Student* students = new Student[size];

    /* ---- 3. Fill the first batch ---- */
    for (int i = 0; i < size; i++) {
        cout << "STUDENT " << i + 1 << endl;

        Student s;                       // temporary object
        cout << "Name: ";                cin >> s.Name;
        cout << "Age: ";                 cin >> s.Age;
        cout << "Gender: ";              cin >> s.Gender;
        cout << "Programming grade: ";   cin >> s.ProgrammingGrade;

        students[i] = s;                 // copy into array
    }

    /* ---- 4. Optional resize: ask user ---- */
    char choice;
    cout << "Do you want a bigger array? (y/n): ";
    cin >> choice;
    if (choice == 'n' || choice == 'N') {   // user declines
        delete[] students;                  // free memory
        return 0;                           // terminate early
    }

    /* ---- 5. User wants resize: read new size ---- */
    int newSize;
    cout << "Enter new size: ";
    cin >> newSize;

    /* ---- 6. Allocate bigger array ---- */
    Student* newStudents = new Student[newSize];

    /* ---- 7. Copy old data across ---- */
    for (int i = 0; i < size; i++) {
        newStudents[i] = students[i];   // element-wise copy
    }

    delete[] students;                  // free old array
    students = newStudents;             // repoint to new array

    /* ---- 8. Fill only the *additional* slots ---- */
    for (int i = size; i < newSize; i++) {
        cout << "STUDENT " << i + 1 << endl;

        Student s;
        cout << "Name: ";                cin >> s.Name;
        cout << "Age: ";                 cin >> s.Age;
        cout << "Gender: ";              cin >> s.Gender;
        cout << "Programming grade: ";   cin >> s.ProgrammingGrade;

        students[i] = s;
    }

    /* ---- 9. Print final list ---- */
    printStudents(students, newSize);

    /* ---- 10. Clean up and pause ---- */
    delete[] students;                  // free final array
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // flush newline
    std::cin.get();                     // wait for Enter
    return 0;
}
