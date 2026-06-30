#include "Programmes.h"
#include "CsvLoader.h"     // reuse trim()
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
using namespace std;

ProgrammeList::ProgrammeList() { capacity = 32; count = 0; data = new Programme[capacity]; }
ProgrammeList::~ProgrammeList() { delete[] data; }

void ProgrammeList::growIfFull() {
    if (count < capacity) return;
    capacity = capacity * 2;
    Programme* bigger = new Programme[capacity];
    for (int i = 0; i < count; i++) bigger[i] = data[i];
    delete[] data;
    data = bigger;
}

void ProgrammeList::add(const Programme& p) { growIfFull(); data[count++] = p; }

bool ProgrammeList::isValidCode(const string& code) const {
    for (int i = 0; i < count; i++)
        if (data[i].code == code) return true;
    return false;
}

string ProgrammeList::nameOf(const string& code) const {
    for (int i = 0; i < count; i++)
        if (data[i].code == code) return data[i].name;
    return "";
}

int ProgrammeList::size() const { return count; }

void ProgrammeList::printCodes() const {
    cout << "  Available programme codes:\n";
    for (int i = 0; i < count; i++) {
        cout << "    " << left << setw(6) << data[i].code
            << " - " << data[i].name << "\n";
    }
}

int loadProgrammes(ProgrammeList& list, const string& filename, bool showMessage) {
    ifstream file(filename);
    if (!file.is_open()) {
        if (showMessage)
            cout << "  WARNING: could not open '" << filename
            << "' - programme codes will not be checked.\n";
        return -1;
    }
    string line;
    int lineNo = 0, loaded = 0;
    while (getline(file, line)) {
        lineNo++;
        if (lineNo == 1 && line.find("ProgrammeCode") != string::npos) continue; // header
        if (trim(line) == "") continue;

        stringstream ss(line);
        string code, name, fac, durText;
        getline(ss, code, ',');
        getline(ss, name, ',');
        getline(ss, fac, ',');
        getline(ss, durText, ',');
        if (trim(code) == "") continue;

        Programme p;
        p.code = trim(code);
        p.name = trim(name);
        p.faculty = trim(fac);
        try { p.duration = stoi(trim(durText)); }
        catch (...) { p.duration = 0; }
        list.add(p);
        loaded++;
    }
    file.close();
    if (showMessage)
        cout << "  Loaded " << loaded << " programme codes from " << filename << ".\n";
    return loaded;
}