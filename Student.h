
#ifndef STUDENT_H
#define STUDENT_H

#include <string>
using namespace std;

class Student {
private:
    int rollNo;
    string name;
    float marks;

public:
    Student(int r, string n, float m);

    int getRollNo() const;
    string getName() const;
    float getMarks() const;

    void display() const;
};

#endif

