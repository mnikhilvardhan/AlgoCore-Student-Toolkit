
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <limits>
#include "Student.h"

using namespace std;

const string FILE_NAME = "students.txt";

// Convert string to lowercase
string toLowerCase(string text) {
    for (char &ch : text) {
        ch = static_cast<char>(
            tolower(static_cast<unsigned char>(ch))
        );
    }
    return text;
}

// Save student records
void saveToFile(const vector<Student>& students) {
    ofstream file(FILE_NAME);

    if (!file.is_open()) {
        cout << "Error: Unable to save student records!\n";
        return;
    }

    for (const Student& s : students) {
        file << s.getRollNo() << ","
             << s.getName() << ","
             << s.getMarks() << "\n";
    }

    file.close();
}

// Load student records
void loadFromFile(vector<Student>& students) {
    ifstream file(FILE_NAME);

    if (!file.is_open()) {
        ofstream createFile(FILE_NAME);
        createFile.close();
        return;
    }

    string line;

    while (getline(file, line)) {
        stringstream ss(line);

        string rollNo, name, marks;

        if (getline(ss, rollNo, ',') &&
            getline(ss, name, ',') &&
            getline(ss, marks)) {

            try {
                int roll = stoi(rollNo);
                float mark = stof(marks);

                students.emplace_back(roll, name, mark);
            }
            catch (...) {
                cout << "Skipping invalid student record.\n";
            }
        }
    }

    file.close();
}

// Add a new student
void addStudent(vector<Student>& students) {
    int rollNo;
    string name;
    float marks;

    cout << "\nEnter Roll Number: ";

    if (!(cin >> rollNo) || rollNo <= 0) {
        cout << "Invalid roll number!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    for (const Student& s : students) {
        if (s.getRollNo() == rollNo) {
            cout << "Roll number already exists!\n";
            return;
        }
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Student Name: ";
    getline(cin, name);

    if (name.empty() || name.find(',') != string::npos) {
        cout << "Invalid name! Name cannot be empty or contain commas.\n";
        return;
    }

    cout << "Enter Marks: ";

    if (!(cin >> marks) || marks < 0 || marks > 100) {
        cout << "Invalid marks! Enter marks between 0 and 100.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    students.emplace_back(rollNo, name, marks);

    saveToFile(students);

    cout << "\nStudent added successfully!\n";
}

// Display all students
void displayStudents(const vector<Student>& students) {
    if (students.empty()) {
        cout << "\nNo student records found.\n";
        return;
    }

    cout << "\n========== STUDENT RECORDS ==========\n";

    cout << "Roll No\tName\t\tMarks\n";
    cout << "-------------------------------------\n";

    for (const Student& s : students) {
        s.display();
    }

    cout << "-------------------------------------\n";
}

// Sort students by marks
void sortStudents(vector<Student>& students) {
    if (students.empty()) {
        cout << "\nNo records available to sort.\n";
        return;
    }

    sort(students.begin(), students.end(),
        [](const Student& a, const Student& b) {
            return a.getMarks() > b.getMarks();
        }
    );

    saveToFile(students);

    cout << "\nStudents sorted by marks (Highest to Lowest).\n";

    displayStudents(students);
}

// Search student by name
void searchStudent(const vector<Student>& students) {
    if (students.empty()) {
        cout << "\nNo student records available.\n";
        return;
    }

    string searchName;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nEnter student name to search: ";
    getline(cin, searchName);

    if (searchName.empty()) {
        cout << "Search name cannot be empty.\n";
        return;
    }

    string target = toLowerCase(searchName);

    auto it = find_if(
        students.begin(),
        students.end(),
        [&target](const Student& s) {
            return toLowerCase(s.getName()).find(target)
                   != string::npos;
        }
    );

    if (it != students.end()) {
        cout << "\nStudent found:\n";
        cout << "Roll No\tName\t\tMarks\n";
        it->display();
    }
    else {
        cout << "\nStudent not found.\n";
    }
}

// Main function
int main() {
    vector<Student> students;

    // Load records when program starts
    loadFromFile(students);

    int choice;

    do {
        cout << "\n====================================\n";
        cout << "       ALGOCORE STUDENT TOOLKIT\n";
        cout << "====================================\n";

        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Sort by Marks\n";
        cout << "4. Search by Name\n";
        cout << "5. Exit\n";

        cout << "====================================\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "\nInvalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addStudent(students);
                break;

            case 2:
                displayStudents(students);
                break;

            case 3:
                sortStudents(students);
                break;

            case 4:
                searchStudent(students);
                break;

            case 5:
                saveToFile(students);
                cout << "\nData saved successfully!\n";
                cout << "Thank you for using AlgoCore!\n";
                break;

            default:
                cout << "\nInvalid choice! Please try again.\n";
        }

    } while (choice != 5);

    return 0;
}
