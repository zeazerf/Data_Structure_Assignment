#pragma once
#include <string>
using namespace std;

// One programme from programmes.csv (the reference/lookup table).
struct Programme {
    string code;        // e.g. CT102
    string name;        // full programme name
    string faculty;     // school / faculty
    int    duration;    // duration in years
};

// A small list of valid programmes, built from scratch (no std::vector).
// Loaded once at start-up from programmes.csv and used to validate the
// programme code when a new student is added manually.
class ProgrammeList {
private:
    Programme* data;
    int capacity;
    int count;
    void growIfFull();
public:
    ProgrammeList();
    ~ProgrammeList();
    void add(const Programme& p);
    bool isValidCode(const string& code) const;   // is this code one of the 25?
    string nameOf(const string& code) const;       // full name for a code (or "")
    int  size() const;
    void printCodes() const;                        // list all valid codes
};

// Load programmes.csv into the list. Returns count loaded, or -1 if missing.
int loadProgrammes(ProgrammeList& list, const string& filename, bool showMessage = true);
