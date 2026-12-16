
#include "Student.h"

Student::Student(string n, int r, double m) {
    name = n;
    roll = r;
    marks = m;
}

string Student::getName() const {
    return name;
}

int Student::getRoll() const {
    return roll;
}

double Student::getMarks() const {
    return marks;
}
