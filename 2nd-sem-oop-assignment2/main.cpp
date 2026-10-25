class Course
{
private:
    string courseCode;
    string courseTitle;
    int creditHours; // Must always be positive (1-6)
                     // ...

    // Default constructor — creates a blank course
    Course()
    {
        courseCode = "N/A";
        courseTitle = "Unknown";
        creditHours = 3;
    }

    Course(string code, string title, int hours)
    {
        courseCode = code;
        courseTitle = title;
        setCreditHours(hours); // Reuses validation logic
    }

    // Getters
    string getCourseCode()
    {
        return courseCode;
    }
    string getCourseTitle()
    {
        return courseTitle;
    }
    int getCreditHours()
    {
        return creditHours;
    }

    // Setters with validation
    void setCourseCode(string code) { courseCode = code; }
    void setCourseTitle(string title) { courseTitle = title; }
    void setCreditHours(int hours)
    {
        if (hours >= 1 && hours <= 6)
            creditHours = hours;
        else
            cout << "Invalid credit hours. Must be between 1 and 6." << endl;
    }
};

// Usage examples:
Course c1;                               // Default — blank placeholder
Course c2("CS101", "Data Structures", 3); // Fully initialized

