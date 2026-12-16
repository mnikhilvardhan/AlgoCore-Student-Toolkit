
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <cctype>
#include "Student.h"

using namespace std;

// Convert text to lowercase
string toLowerCase(string text) {
    for (char &c : text) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return text;
}

// Save student records
void saveToFile(const vector<Student>& students) {
    ofstream file("students.txt");

    for (const Student& s : students) {
        file << s.getName() << ","
             << s.getRoll() << ","
             << s.getMarks() << "\n";
    }

    file.close();
}

// Load student records
void loadFromFile(vector<Student>& students) {
    ifstream file("students.txt");

    if (!file.is_open()) {
        return;
    }

    string line;

    while (getline(file, line)) {
        stringstream ss(line);

        string name, rollText, marksText;

        getline(ss, name, ',');
        getline(ss, rollText, ',');
        getline(ss, marksText);

        try {
            int roll = stoi(rollText);
            double marks = stod(marksText);

            students.emplace_back(name, roll, marks);
        }
        catch (...) {
            cout << "Skipping invalid record.\n";
        }
    }

    file.close();
}

// Read a valid integer
int readInt(string message) {
    string input;
    int value;
    while (true) {
        cout << message;
        getline(cin, input);

        stringstream ss(input);
        char extra;

        if (ss >> value && !(ss >> extra)) {
            return value;
        }

        cout << "Invalid input! Enter a number.\n";
    }
}

// Read valid marks
double readMarks() {
    string input;
    double marks;

    while (true) {
        cout << "Enter marks (0-100): ";
        getline(cin, input);

        stringstream ss(input);
        char extra;

        if (ss >> marks && !(ss >> extra)
            && marks >= 0 && marks <= 100) {
            return marks;
        }

        cout << "Enter valid marks between 0 and 100.\n";
    }
}

// Add student
void addStudent(vector<Student>& students) {
    string name;

    cout << "Enter student name: ";
    getline(cin, name);

    if (name.empty() || name.find(',') != string::npos) {
        cout << "Invalid name. Try again.\n";
        return;
    }

    int roll = readInt("Enter roll number: ");
    double marks = readMarks();

    students.emplace_back(name, roll, marks);

    saveToFile(students);

    cout << "Student added successfully!\n";
}

// Display students
void showStudents(const vector<Student>& students) {
    if (students.empty()) {
        cout << "No student records found.\n";
        return;
    }

    cout << "\n========== STUDENT RECORDS ==========\n";

    cout << left << setw(20) << "Name"
         << setw(12) << "Roll"
         << "Marks\n";

    cout << "-------------------------------------\n";

    for (const Student& s : students) {
        cout << left << setw(20) << s.getName()
             << setw(12) << s.getRoll()
             << fixed << setprecision(2)
             << s.getMarks() << "\n";
    }
}

// Sort students by marks
void sortStudents(vector<Student>& students) {
    sort(students.begin(), students.end(),
        [](const Student& a, const Student& b) {
            return a.getMarks() > b.getMarks();
        });

    cout << "\nStudents sorted by marks!\n";

    showStudents(students);
}

// Search student by name
void searchStudent(const vector<Student>& students) {
    string searchName;

    cout << "Enter name to search: ";
    getline(cin, searchName);

    string target = toLowerCase(searchName);

    auto it = find_if(students.begin(), students.end(),
        [&target](const Student& s) {
            return toLowerCase(s.getName()).find(target)
                   != string::npos;
        });

    if (it != students.end()) {
        cout << "\nStudent found!\n";
        cout << "Name: " << it->getName() << "\n";
        cout << "Roll: " << it->getRoll() << "\n";
        cout << "Marks: " << it->getMarks() << "\n";
    }
    else {
        cout << "Student not found.\n";
    }
}

int main() {
    vector<Student> students;

    loadFromFile(students);

    cout << "Welcome to AlgoCore Student Toolkit!\n";

    int choice;

    do {
        cout << "\n===== AlgoCore Student Toolkit =====\n";
        cout << "1. Add Student\n";
        cout << "2. Show All Students\n";
        cout << "3. Sort by Marks\n";
        cout << "4. Search by Name\n";
        cout << "5. Quit\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                addStudent(students);
                break;

            case 2:
                showStudents(students);
                break;

            case 3:
                sortStudents(students);
                break;

            case 4:
                searchStudent(students);
                break;

            case 5:
                saveToFile(students);
                cout << "Records saved. Goodbye!\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 5);

    return 0;
}

