#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

double getGradePoint(string grade) {
    for (char &c : grade) c = toupper(c);

    if (grade == "A+" || grade == "A") return 4.0;
    if (grade == "A-") return 3.7;
    if (grade == "B+") return 3.3;
    if (grade == "B")  return 3.0;
    if (grade == "B-") return 2.7;
    if (grade == "C+") return 2.3;
    if (grade == "C")  return 2.0;
    if (grade == "C-") return 1.7;
    if (grade == "D")  return 1.0;
    if (grade == "F")  return 0.0;
    return -1.0;
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    const string RESET  = "\033[0m";
    const string BOLD   = "\033[1m";
    const string RED    = "\033[31m";
    const string GREEN  = "\033[32m";
    const string YELLOW = "\033[33m";
    const string BLUE   = "\033[34m";
    const string CYAN   = "\033[36m";
    const string MAG    = "\033[35m";

    char again = 'y';

    while (true) {
        cout << "\n" << CYAN << BOLD
             << "============================================\n"
             << "              CGPA CALCULATOR               \n"
             << "============================================\n"
             << RESET;

        int numCourses;
        while (true) {
            cout << YELLOW << "Enter number of courses: " << RESET;
            if (cin >> numCourses && numCourses > 0) break;
            cout << RED << "Invalid input. Enter a positive number.\n" << RESET;
            clearInput();
        }

        vector<string> grades(numCourses);
        vector<int> creditHours(numCourses);

        double totalCredits = 0.0;
        double totalGradePoints = 0.0;

        for (int i = 0; i < numCourses; i++) {
            cout << "\n" << BLUE << BOLD << "Course " << i + 1 << RESET << "\n";

            while (true) {
                cout << MAG << "Enter Grade (A+, A, A-, B+, B, B-, C+, C, C-, D, F): " << RESET;
                cin >> grades[i];
                double gp = getGradePoint(grades[i]);
                if (gp >= 0.0) break;
                cout << RED << "Invalid grade. Try again.\n" << RESET;
            }

            while (true) {
                cout << MAG << "Enter Credit Hours: " << RESET;
                if (cin >> creditHours[i] && creditHours[i] > 0) break;
                cout << RED << "Invalid credit hours. Enter a positive integer.\n" << RESET;
                clearInput();
            }

            double gp = getGradePoint(grades[i]);
            totalCredits += creditHours[i];
            totalGradePoints += gp * creditHours[i];

            cout << GREEN << "Saved: Grade " << grades[i]
                 << " (" << fixed << setprecision(1) << gp
                 << ")  |  Credits: " << creditHours[i] << RESET << "\n";
        }

        double gpa = (totalCredits > 0) ? (totalGradePoints / totalCredits) : 0.0;

        cout << "\n" << CYAN << BOLD
             << "--------------- RESULT SUMMARY --------------\n"
             << RESET;

        cout << left << setw(10) << "Course"
             << setw(12) << "Grade"
             << setw(14) << "Credits"
             << setw(16) << "Grade Points"
             << "\n";

        cout << CYAN << "--------------------------------------------\n" << RESET;

        for (int i = 0; i < numCourses; i++) {
            double gp = getGradePoint(grades[i]);
            double points = gp * creditHours[i];

            cout << left << setw(10) << (to_string(i + 1))
                 << setw(12) << grades[i]
                 << setw(14) << creditHours[i]
                 << setw(16) << fixed << setprecision(2) << points
                 << "\n";
        }

        cout << CYAN << "--------------------------------------------\n" << RESET;

        cout << YELLOW << fixed << setprecision(2);
        cout << "Total Credits     : " << totalCredits << "\n";
        cout << "Total GradePoints : " << totalGradePoints << "\n";
        cout << GREEN << BOLD << "Semester GPA/CGPA : " << gpa << RESET << "\n";

        while (true) {
            cout << "\n" << YELLOW << "Use again? (y/n): " << RESET;
            cin >> again;
            again = tolower(again);

            if (again == 'y' || again == 'n') break;
            cout << RED << "Please enter only y or n.\n" << RESET;
        }

        if (again == 'n') {
            cout << "\n" << GREEN << BOLD << "Goodbye! Thanks for using CGPA Calculator.\n" << RESET;
            break;
        }
    }

    return 0;
}
