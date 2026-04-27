// =============================================================
//  MULTI-COURSE STUDENT GRADING SYSTEM
//  Based on Year 1 Courses in MIS
//  Minimum 5 courses per student
// =============================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <sstream>
#include <limits>

using namespace std;

// ============================================================
//  DATA STRUCTURES
// ============================================================

struct Course {
    string name;
    double score;    // 0 to 100
    int    credits;  // 3, 4, or 6
};

struct Student {
    string         name;
    vector<Course> courses;
    double         gpa;
    char           overallGrade;
    string         academicStatus;
};

// ============================================================
//  GRADE / GPA MAPPING  (Score -> GPA points)
// ============================================================

double scoreToGPA(double score) {
    if (score >= 90.0) return 4.0;
    if (score >= 80.0) return 3.0;
    if (score >= 70.0) return 2.0;
    if (score >= 60.0) return 1.0;
    return 0.0;
}

char scoreToGrade(double score) {
    if (score >= 90.0) return 'A';
    if (score >= 80.0) return 'B';
    if (score >= 70.0) return 'C';
    if (score >= 60.0) return 'D';
    return 'F';
}

// Overall classification based on final GPA
char gpaToOverallGrade(double gpa) {
    if (gpa >= 3.5) return 'A';
    if (gpa >= 3.0) return 'B';
    if (gpa >= 2.0) return 'C';
    if (gpa >= 1.0) return 'D';
    return 'F';
}

// Academic standing
string academicStanding(double gpa) {
    if (gpa >= 2.0) return "PASS";
    if (gpa >= 1.0) return "PROBATION";
    return "FAIL";
}

// Weighted GPA = sum(gpa_points * credits) / sum(credits)
double calculateGPA(const vector<Course>& courses) {
    double totalPoints  = 0.0;
    int    totalCredits = 0;
    for (size_t i = 0; i < courses.size(); i++) {
        totalPoints  += scoreToGPA(courses[i].score) * courses[i].credits;
        totalCredits += courses[i].credits;
    }
    return (totalCredits == 0) ? 0.0 : totalPoints / totalCredits;
}

// ============================================================
//  SAFE INPUT HELPERS  (all read a full line, then parse)
// ============================================================

// Read a non-empty string (spaces allowed)
string readString(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        getline(cin, line);
        if (!line.empty()) return line;
        cout << "  [!] Input cannot be empty. Try again.\n";
    }
}

// Read an integer in [minVal, maxVal]
int readInt(const string& prompt, int minVal, int maxVal) {
    string line;
    while (true) {
        cout << prompt;
        getline(cin, line);
        istringstream iss(line);
        int val;
        if (iss >> val && val >= minVal && val <= maxVal) return val;
        cout << "  [!] Please enter a whole number between "
             << minVal << " and " << maxVal << ".\n";
    }
}

// Read a double in [minVal, maxVal]
double readDouble(const string& prompt, double minVal, double maxVal) {
    string line;
    while (true) {
        cout << prompt;
        getline(cin, line);
        istringstream iss(line);
        double val;
        if (iss >> val && val >= minVal && val <= maxVal) return val;
        cout << "  [!] Please enter a number between "
             << minVal << " and " << maxVal << ".\n";
    }
}

// Read credits (must be 3, 4, or 6)
int readCredits(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        getline(cin, line);
        istringstream iss(line);
        int val;
        if (iss >> val && (val == 3 || val == 4 || val == 6)) return val;
        cout << "  [!] Credits must be 3, 4, or 6. Try again.\n";
    }
}

// ============================================================
//  DISPLAY HELPERS
// ============================================================

void printLine(char ch, int width) {
    for (int i = 0; i < width; i++) cout << ch;
    cout << "\n";
}

void printReport(const Student& s) {
    printLine('=', 62);
    cout << "  STUDENT REPORT\n";
    printLine('=', 62);
    cout << "  Student Name   : " << s.name << "\n";
    cout << "  Total Courses  : " << s.courses.size() << "\n";
    printLine('-', 62);
    cout << left  << setw(24) << "  Course"
         << right << setw(8)  << "Score"
                  << setw(9)  << "Credits"
                  << setw(8)  << "Grade"
                  << setw(7)  << "GPA"
         << "\n";
    printLine('-', 62);

    for (size_t i = 0; i < s.courses.size(); i++) {
        const Course& c = s.courses[i];
        cout << "  " << left  << setw(22) << c.name
             << right << fixed << setprecision(1)
                      << setw(6)  << c.score
                      << setw(9)  << c.credits
                      << setw(8)  << scoreToGrade(c.score)
                      << setw(7)  << scoreToGPA(c.score)
             << "\n";
    }

    printLine('-', 62);
    cout << fixed << setprecision(2);
    cout << "\n  Final GPA      : " << s.gpa << " / 4.00\n";
    cout << "  Overall Grade  : " << s.overallGrade << "\n";
    cout << "  Academic Status: " << s.academicStatus << "\n";
    printLine('=', 62);
    cout << "\n";
}

// ============================================================
//  MAIN
// ============================================================

int main() {
    printLine('=', 62);
    cout << "    MULTI-COURSE STUDENT GRADING SYSTEM\n";
    cout << "    (Year 1 - MIS Programme)\n";
    printLine('=', 62);
    cout << "\n";

    int numStudents = readInt("Enter number of students: ", 1, 100);
    vector<Student> students(numStudents);

    for (int i = 0; i < numStudents; i++) {
        Student& s = students[i];

        cout << "\n";
        printLine('-', 62);
        cout << "  STUDENT " << (i + 1) << " of " << numStudents << "\n";
        printLine('-', 62);

        s.name = readString("  Enter student name: ");

        int numCourses = readInt("  Number of courses (min 5, max 20): ", 5, 20);
        s.courses.resize(numCourses);

        for (int j = 0; j < numCourses; j++) {
            Course& c = s.courses[j];
            cout << "\n  --- Course " << (j + 1) << " of " << numCourses << " ---\n";

            c.name    = readString("  Course name    : ");
            c.score   = readDouble("  Score (0-100)  : ", 0.0, 100.0);
            c.credits = readCredits("  Credits (3/4/6): ");
        }

        // Calculate results
        s.gpa            = calculateGPA(s.courses);
        s.overallGrade   = gpaToOverallGrade(s.gpa);
        s.academicStatus = academicStanding(s.gpa);

        cout << "\n  [Recorded] " << s.name << " - GPA: "
             << fixed << setprecision(2) << s.gpa
             << " | Grade: " << s.overallGrade
             << " | Status: " << s.academicStatus << "\n";
    }

    // ---- Print all reports --------------------------------
    cout << "\n";
    printLine('*', 62);
    cout << "                   GRADING RESULTS\n";
    printLine('*', 62);
    cout << "\n";

    for (int i = 0; i < numStudents; i++) {
        printReport(students[i]);
    }

    // ---- Summary table -----------------------------------
    printLine('=', 62);
    cout << "  SUMMARY TABLE\n";
    printLine('=', 62);
    cout << left  << setw(24) << "  Student"
         << right << setw(8)  << "GPA"
                  << setw(10) << "Grade"
                  << setw(14) << "Status"
         << "\n";
    printLine('-', 62);

    for (int i = 0; i < numStudents; i++) {
        const Student& s = students[i];
        cout << "  " << left  << setw(22) << s.name
             << right << fixed << setprecision(2)
                      << setw(6)  << s.gpa
                      << setw(10) << s.overallGrade
                      << setw(14) << s.academicStatus
             << "\n";
    }

    printLine('=', 62);
    cout << "\nProgram completed successfully.\n";
    return 0;
}
