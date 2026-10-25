#include <iostream>
#include <string>

using namespace std;

class Course {
public:
    string courseName;
    int courseCode;
    int credits;
    int maxEnrollment;
    int currentEnrollment;

    Course() {
        courseName = "N/A";
        courseCode = 0;
        credits = 0;
        maxEnrollment = 0;
        currentEnrollment = 0;
    }

    Course(string name, int code, int cred, int maxE) {
        courseName = name;
        courseCode = code;
        credits = cred;
        maxEnrollment = maxE;
        currentEnrollment = 0;
    }

    void setCourseName(string name) {
        courseName = name;
    }

    void setCourseCode(int code) {
        courseCode = code;
    }

    void setCredits(int cred) {
        credits = cred;
    }

    void setMaxEnrollment(int maxE) {
        maxEnrollment = maxE;
    }

    string getCourseName() {
        return courseName;
    }

    int getCourseCode() {
        return courseCode;
    }

    int getCredits() {
        return credits;
    }

    int getMaxEnrollment() {
        return maxEnrollment;
    }

    void enrollStudent() {
        if (currentEnrollment < maxEnrollment) {
            currentEnrollment++;
            cout << "Student enrolled. Total: " << currentEnrollment << endl;
        } else {
            cout << "Course is full!" << endl;
        }
    }

    void dropStudent() {
        if (currentEnrollment > 0) {
            currentEnrollment--;
            cout << "Student dropped. Total: " << currentEnrollment << endl;
        } else {
            cout << "No students to drop!" << endl;
        }
    }

    void displayCourseInfo() {
        cout << "Course Name: " << courseName << endl;
        cout << "Course Code: " << courseCode << endl;
        cout << "Credits: " << credits << endl;
        cout << "Max Enrollment: " << maxEnrollment << endl;
        cout << "Current Enrollment: " << currentEnrollment << endl;
        cout << endl;
    }
};

int main() {

    Course c1;
    c1.displayCourseInfo();

    c1.setCourseName("Object Oriented Programming");
    c1.setCourseCode(2201);
    c1.setCredits(3);
    c1.setMaxEnrollment(3);
    c1.displayCourseInfo();

    cout << c1.getCourseName() << endl;
    cout << c1.getCourseCode() << endl;
    cout << c1.getCredits() << endl;
    cout << c1.getMaxEnrollment() << endl;
    cout << endl;

    Course c2("Data Structures", 2203, 3, 2);
    c2.displayCourseInfo();

    c2.enrollStudent();
    c2.enrollStudent();
    c2.enrollStudent();
    cout << endl;

    c2.dropStudent();
    c2.dropStudent();
    c2.dropStudent();
    cout << endl;

    c2.displayCourseInfo();

    return 0;
}