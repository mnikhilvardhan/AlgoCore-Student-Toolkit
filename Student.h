
#ifndef STUDENT_H
#define STUDENT_H

#include <string>
using namespace std;

class Student {
private:
    string name;
    int roll;
    double marks;

public:
    Student(string n, int r, double m);

    string getName() const;
    int getRoll() const;
    double getMarks() const;
};

#endif
