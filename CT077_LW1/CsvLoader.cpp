#include "CsvLoader.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

string trim(const string& s) {
    int start = 0;
    int end = (int)s.size() - 1;
    while (start <= end && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) start++;
    while (end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\r' || s[end] == '\n')) end--;
    if (start > end) return "";
    return s.substr(start, end - start + 1);
}

int loadFile(StudentArray& arr, const string& filename, bool showMessage) {
    ifstream file(filename);
    if (!file.is_open()) {
        if (showMessage) cout << "  ERROR: cannot open file '" << filename << "'\n";
        return -1;
    }

    arr.clear();                       // start fresh on every load
    string line;
    int lineNo = 0, loaded = 0, skipped = 0;

    while (getline(file, line)) {
        lineNo++;
        if (lineNo == 1 && line.find("StudentID") != string::npos) continue; // header
        if (trim(line) == "") continue;                                       // blank

        stringstream ss(line);
        string id, name, prog, yearText, cgpaText, contact;
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, prog, ',');
        getline(ss, yearText, ',');
        getline(ss, cgpaText, ',');
        getline(ss, contact, ',');                 // 6th column (optional)

        // a valid line must have the first 5 fields
        if (id == "" || name == "" || prog == "" || yearText == "" || cgpaText == "") {
            skipped++; continue;
        }

        Student s;
        s.id = trim(id); s.name = trim(name); s.programme = trim(prog);
        s.contact = trim(contact);
        try {
            s.year = stoi(trim(yearText));
            s.cgpa = stod(trim(cgpaText));
        }
        catch (...) { skipped++; continue; }     // non-numeric year/cgpa

        if (s.cgpa < 0.0 || s.cgpa > 4.0) { skipped++; continue; } // bad CGPA

        arr.addStudent(s, false);                  // bulk load, no dup check
        loaded++;
    }
    file.close();

    if (showMessage) {
        cout << "  Loaded " << loaded << " records from " << filename;
        if (skipped > 0) cout << " (skipped " << skipped << " malformed line(s))";
        cout << "\n";
    }
    return loaded;
}
