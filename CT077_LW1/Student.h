#pragma once
#include <string>
using namespace std;

// ---------------------------------------------------------------------
// A single student record. Matches the 6 columns in students_XXX.csv:
// StudentID, FullName, ProgrammeCode, YearOfStudy, CGPA, ContactNumber
// ---------------------------------------------------------------------
struct Student {
    string id;          // TP number, the unique key (e.g. TP112399)
    string name;        // full name
    string programme;   // programme code (e.g. CT105)
    int    year;        // year of study (1 - 4)
    double cgpa;        // 0.00 - 4.00
    string contact;     // mobile number (e.g. 012-2975665)
};
