
#include <iostream>
#include "Student.h"

using namespace std;

Student::Student(int r, string n, float m) {
    rollNo = r;
    name = n;
    marks = m;
}

int Student::getRollNo() const {
    return rollNo;
}

string Student::getName() const {
    return name;
}

float Student::getMarks() const {
    return marks;
}

void Student::display() const {
    cout << rollNo << "\t"
         << name << "\t"
         << marks << endl;
}
