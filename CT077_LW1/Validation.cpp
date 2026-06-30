#include "Validation.h"
#include <cctype>

bool isValidID(const string& id) {
    if (id.size() != 8) return false;
    if (id[0] != 'T' || id[1] != 'P') return false;
    for (int i = 2; i < 8; i++)
        if (!isdigit((unsigned char)id[i])) return false;
    return true;
}

bool isValidName(const string& name) {
    if (name.empty()) return false;
    for (char c : name) {
        if (!(isalpha((unsigned char)c) || c == ' ' || c == '-' || c == '\''))
            return false;
    }
    return true;
}

bool isValidYear(int year) {
    return year >= 1 && year <= 4;
}

bool isValidCGPA(double cgpa) {
    return cgpa >= 0.0 && cgpa <= 4.0;
}
