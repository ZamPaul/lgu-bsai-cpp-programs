#include <iostream>
#include <string>
using namespace std;

class Course {
private:
    string courseName;
    int courseCode;
    int credits;
    int maxEnrollment;
    int currentEnrollment; // keep tracks of how many students are enrolled

public:
    // ─── Constructors
    // Default constructor
    Course() {
        courseName = "Unnamed Course";
        courseCode = 0;
        credits = 0;
        maxEnrollment = 0;
        currentEnrollment = 0;
        cout << "[Default Constructor] Course object created.\n";
    }

    Course(string name, int code, int cred, int maxEnroll) {
        courseName = name;
        courseCode = code;
        credits = cred;
        maxEnrollment = maxEnroll;
        currentEnrollment = 0;
        cout << "[Parameterized Constructor] Course '" << courseName << "' created.\n";
    }

    // ─── Setters 
    void setCourseName(string name) { 
        courseName = name;
    }
    void setCourseCode(int code) { 
        courseCode = code; 
    }
    void setCredits(int cred) { 
        credits = cred; 
    }
    void setMaxEnrollment(int max) { 
        maxEnrollment = max; 
    }

    // ─── Getters 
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

    // ─── Member Functions
    void enrollStudent() {
        if (currentEnrollment < maxEnrollment) {
            currentEnrollment++;
            cout << "Student enrolled in '" << courseName << "'. "
                 << "Enrollment: " << currentEnrollment
                 << "/" << maxEnrollment << "\n";
        }
        else {
            cout << "Cannot enroll: '" << courseName << "' is full ("
                 << maxEnrollment << "/" << maxEnrollment << ").\n";
        }
    }

    void dropStudent() {
        if (currentEnrollment > 0) {
            currentEnrollment--;
            cout << "Student dropped from '" << courseName << "'. "
                 << "Enrollment: " << currentEnrollment
                 << "/" << maxEnrollment << "\n";
        }
        else {
            cout << "Cannot drop: No students enrolled in '"
                 << courseName << "'.\n";
        }
    }

    void displayCourseInfo() {
        cout << "\n----- Course Information -----\n";
        cout << "  Name       : " << courseName << "\n";
        cout << "  Code       : " << courseCode << "\n";
        cout << "  Credits    : " << credits << "\n";
        cout << "  Capacity   : " << maxEnrollment << "\n";
        cout << "  Enrolled   : " << currentEnrollment << "\n";
        cout << "------------------------------\n";
    }
};

// ─── Driver Program (main) 
int main() {

    cout << "=== Creating Course Objects ===\n\n";

    // 1. Object using default constructor
    Course c1;
    c1.displayCourseInfo();

    cout << "\n=== Updating c1 via Setters ===\n";
    c1.setCourseName("Introduction to Programming");
    c1.setCourseCode(1101);
    c1.setCredits(3);
    c1.setMaxEnrollment(3);
    c1.displayCourseInfo();
=
    cout << "\n=== Reading c1 via Getters ===\n";
    cout << "  Course Name : " << c1.getCourseName() << "\n";
    cout << "  Course Code : " << c1.getCourseCode() << "\n";
    cout << "  Credits     : " << c1.getCredits() << "\n";
    cout << "  Max Enroll  : " << c1.getMaxEnrollment() << "\n";

    cout << "\n=== Creating c2 with Parameterized Constructor ===\n\n";
    Course c2("Data Structures", 2203, 3, 2);
    c2.displayCourseInfo();

    cout << "\n=== Enrolling Students in c2 ===\n";
    c2.enrollStudent(); // 1/2
    c2.enrollStudent(); // 2/2
    c2.enrollStudent(); // should print "course is full"

    cout << "\n=== Dropping a Student from c2 ===\n";
    c2.dropStudent(); // 1/2
    c2.dropStudent(); // 0/2
    c2.dropStudent(); // should print "no students enrolled"

    cout << "\n=== Final State of c2 ===\n";
    c2.displayCourseInfo();

    return 0;
}