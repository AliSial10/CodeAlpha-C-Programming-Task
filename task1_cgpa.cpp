#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <cctype>
#include <algorithm>

using namespace std;

struct Course {
    string name;
    string gradeInput;
    double gradePoint;
    double creditHours;
    double totalPoints;
};

double convertGradeToPoint(const string& input, bool& valid) {
    valid = true;
    string g = input;
    for (char& ch : g) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));

    if (g == "A+" || g == "A") return 4.0;
    if (g == "A-") return 3.7;
    if (g == "B+") return 3.3;
    if (g == "B")  return 3.0;
    if (g == "B-") return 2.7;
    if (g == "C+") return 2.3;
    if (g == "C")  return 2.0;
    if (g == "C-") return 1.7;
    if (g == "D+") return 1.3;
    if (g == "D")  return 1.0;
    if (g == "F")  return 0.0;

    // Also allow numeric grade point input (0.0 to 4.0)
    try {
        size_t idx = 0;
        double val = stod(input, &idx);
        if (idx == input.length() && val >= 0.0 && val <= 4.0) {
            return val;
        }
    } catch (...) {
        // Not a valid number
    }

    valid = false;
    return 0.0;
}

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    int numCourses;
    cout << "========================================\n";
    cout << "          CGPA Calculator (C++)         \n";
    cout << "========================================\n";

    cout << "Enter the number of courses in this semester: ";
    while (!(cin >> numCourses) || numCourses <= 0) {
        cout << "Invalid input. Please enter a positive integer: ";
        clearInputBuffer();
    }
    clearInputBuffer();

    vector<Course> courses(numCourses);
    double semesterCredits = 0.0;
    double semesterGradePoints = 0.0;

    cout << "\nNote: Enter grade as letter (A+, A, A-, B+, B, B-, C+, C, C-, D+, D, F)\n"
         << "      or numeric grade points (0.0 to 4.0).\n";

    for (int i = 0; i < numCourses; ++i) {
        cout << "\n--- Course " << (i + 1) << " ---\n";
        cout << "Course Name: ";
        getline(cin, courses[i].name);
        if (courses[i].name.empty()) {
            courses[i].name = "Course " + to_string(i + 1);
        }

        bool validGrade = false;
        while (!validGrade) {
            cout << "Grade (e.g., A, B+, 3.5): ";
            cin >> courses[i].gradeInput;
            courses[i].gradePoint = convertGradeToPoint(courses[i].gradeInput, validGrade);
            if (!validGrade) {
                cout << "Invalid grade. Please try again.\n";
            }
        }

        cout << "Credit Hours: ";
        while (!(cin >> courses[i].creditHours) || courses[i].creditHours <= 0) {
            cout << "Invalid credit hours. Enter a positive number: ";
            clearInputBuffer();
        }
        clearInputBuffer();

        courses[i].totalPoints = courses[i].gradePoint * courses[i].creditHours;
        semesterCredits += courses[i].creditHours;
        semesterGradePoints += courses[i].totalPoints;
    }

    double semesterGPA = semesterGradePoints / semesterCredits;

    // Previous semesters for overall CGPA
    char hasPrevious;
    double prevCredits = 0.0, prevCGPA = 0.0;
    cout << "\nDo you have previous semesters' credits to include for overall CGPA? (y/n): ";
    cin >> hasPrevious;

    if (tolower(static_cast<unsigned char>(hasPrevious)) == 'y') {
        cout << "Enter total previous credit hours: ";
        while (!(cin >> prevCredits) || prevCredits < 0) {
            cout << "Invalid input. Enter 0 or a positive number: ";
            clearInputBuffer();
        }
        if (prevCredits > 0) {
            cout << "Enter previous CGPA (0.0 - 4.0): ";
            while (!(cin >> prevCGPA) || prevCGPA < 0.0 || prevCGPA > 4.0) {
                cout << "Invalid CGPA. Enter a value between 0.0 and 4.0: ";
                clearInputBuffer();
            }
        }
    }

    double totalCredits = semesterCredits + prevCredits;
    double totalGradePoints = semesterGradePoints + (prevCGPA * prevCredits);
    double overallCGPA = totalGradePoints / totalCredits;

    // Display results
    cout << "\n==================================================================\n";
    cout << left << setw(22) << "Course"
         << setw(10) << "Grade"
         << setw(12) << "Point"
         << setw(10) << "Credits"
         << setw(12) << "Grade Pts" << "\n";
    cout << "------------------------------------------------------------------\n";

    cout << fixed << setprecision(2);
    for (const auto& c : courses) {
        cout << left << setw(22) << c.name.substr(0, 20)
             << setw(10) << c.gradeInput
             << setw(12) << c.gradePoint
             << setw(10) << c.creditHours
             << setw(12) << c.totalPoints << "\n";
    }

    cout << "------------------------------------------------------------------\n";
    cout << "Semester Total Credits     : " << semesterCredits << "\n";
    cout << "Semester Total Grade Points: " << semesterGradePoints << "\n";
    cout << "Semester GPA               : " << semesterGPA << "\n";
    cout << "Overall Total Credits      : " << totalCredits << "\n";
    cout << "Overall CGPA               : " << overallCGPA << "\n";
    cout << "==================================================================\n";

    return 0;
}