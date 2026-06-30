#pragma once
#include <string>
using namespace std;

// Input validation rules used by the menu (manual Add) and CSV loader.
bool isValidID(const string& id);       // "TP" + 6 digits  (8 chars)
bool isValidName(const string& name);   // letters, spaces, - and ' only
bool isValidYear(int year);             // 1 .. 4
bool isValidCGPA(double cgpa);          // 0.0 .. 4.0
