
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <cmath>
#include <limits>

using namespace std;

// Structure to store student details
struct Student {
    string name;
    int roll;
    double marks;
};

// Function to add a student
void addStudent(vector<Student>& students) {
    Student s;

    cout << "\nEnter student name: ";
    getline(cin >> ws, s.name);

    cout << "Enter roll number: ";
    while (!(cin >> s.roll) || s.roll <= 0) {
        cout << "Invalid roll number! Enter again: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Enter marks (0-100): ";
    while (!(cin >> s.marks) || !isfinite(s.marks)
           || s.marks < 0 || s.marks > 100) {
        cout << "Invalid marks! Enter again: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    students.push_back(s);

    cout << "\nStudent added successfully!\n";
}

// Function to display all students
void printAll(const vector<Student>& students) {
    if (students.empty()) {
        cout << "\nNo student records found!\n";
        return;
    }

    cout << "\n========== STUDENT RECORDS ==========\n";

    cout << left << setw(20) << "Name"
         << setw(15) << "Roll"
         << setw(10) << "Marks" << "\n";

    cout << "---------------------------------------------\n";

    for (const Student& s : students) {
        cout << left << setw(20) << s.name
             << setw(15) << s.roll
             << fixed << setprecision(2)
             << s.marks << "\n";
    }
}

// Main function
int main() {
    vector<Student> students;
    int choice;

    while (true) {
        cout << "\n===== AlgoCore Student Toolkit =====\n";
        cout << "1. Add Student\n";
        cout << "2. Show All Students\n";
        cout << "3. Quit\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addStudent(students);
                break;

            case 2:
                printAll(students);
                break;

            case 3:
                cout << "\nThank you for using AlgoCore!\n";
                return 0;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    }
}
