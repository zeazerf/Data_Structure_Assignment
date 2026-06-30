#include "Menu.h"
#include "StudentArray.h"
#include "CsvLoader.h"
#include "Validation.h"
#include "Programmes.h"
#include "Measurement.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
using namespace std;

// ---------------------------------------------------------------------
// Welcome banner shown once when the program starts.
// ---------------------------------------------------------------------
static void printWelcome() {
    cout << "\n";
    cout << "================================================================\n";
    cout << "         CT077 LAB WORK #1  -  STUDENT RECORDS SYSTEM\n";
    cout << "      Array Implementation   |   Member B: Afaz (TP085984)\n";
    cout << "================================================================\n";
    cout << "  Welcome! This program stores student records in a dynamic\n";
    cout << "  array and can search, sort and measure performance on them.\n";
    cout << "================================================================\n";
}

// Dataset selection menu. Loads the chosen dataset into 'arr'.
// If allowExit is true, option 0 = exit the whole application.
// Returns 1 if a dataset was chosen, 0 if the user chose to exit.
static int datasetMenu(StudentArray& arr, bool allowExit) {
    cout << "\n  SELECT A DATASET:\n";
    cout << "  --------------------------------------------\n";
    cout << "    1. Small        -      500 students\n";
    cout << "    2. Medium       -    2,000 students\n";
    cout << "    3. Large        -    8,000 students\n";
    cout << "    4. Very Large   -   30,000 students\n";
    cout << "    5. Custom file  -   (enter a filename)\n";
    cout << "    6. Empty list   -   (start with no data)\n";
    if (allowExit) cout << "    0. Exit application\n";
    cout << "  --------------------------------------------\n";

    while (true) {
        cout << (allowExit ? "  Your choice (0-6): " : "  Your choice (1-6): ");
        string c;
        if (!getline(cin, c)) return 0;          // end-of-input -> treat as exit
        c = trim(c);

        if (allowExit && c == "0") return 0;     // exit the whole application
        else if (c == "1") { loadFile(arr, "students_500.csv", true); return 1; }
        else if (c == "2") { loadFile(arr, "students_2000.csv", true); return 1; }
        else if (c == "3") { loadFile(arr, "students_8000.csv", true); return 1; }
        else if (c == "4") { loadFile(arr, "students_30000.csv", true); return 1; }
        else if (c == "5") {
            cout << "  Enter CSV filename: ";
            string file;
            if (!getline(cin, file)) return 0;
            file = trim(file);
            if (file != "") loadFile(arr, file, true);
            return 1;
        }
        else if (c == "6") { arr.clear(); cout << "  Now using an empty list.\n"; return 1; }
        else cout << "  Invalid choice. Please enter a number between "
            << (allowExit ? "0" : "1") << " and 6.\n";
    }
}

static void printMenu(int loadedCount) {
    cout << "\n==================== MAIN MENU ====================\n";
    cout << "   1. Add a student\n";
    cout << "   2. Delete a student by ID\n";
    cout << "   3. Search by ID    (Linear Search)\n";
    cout << "   4. Search by Name  (Linear Search)\n";
    cout << "   5. Search by ID    (Binary Search)\n";
    cout << "   6. Sort by CGPA    (Merge Sort)\n";
    cout << "   7. Sort by CGPA    (Quick Sort - 3 way)\n";
    cout << "   8. Display all (first 20)\n";
    cout << "   9. Count + approx memory\n";
    cout << "  10. Load a different dataset\n";
    cout << "  11. Run Measurements (all 4 datasets)\n";
    cout << "   0. Back to dataset menu\n";
    cout << "  --------------------------------------------------\n";
    cout << "  Records currently loaded: " << loadedCount << "\n";
    cout << "  Your choice (0-11): ";
}

// =====================================================================
//  PER-FIELD INPUT HELPERS (validate immediately, re-ask until valid)
//  Each returns false if the user types 'cancel' or input ends.
// =====================================================================

// Read one trimmed line. Returns false on cancel / end-of-input.
static bool askLine(const string& prompt, string& out) {
    cout << prompt;
    if (!getline(cin, out)) return false;
    out = trim(out);
    string lower = out;
    for (char& ch : lower) ch = (char)tolower((unsigned char)ch);
    if (lower == "cancel") return false;
    return true;
}

static bool isAllDigits(const string& s) {
    if (s.empty()) return false;
    for (char c : s) if (!isdigit((unsigned char)c)) return false;
    return true;
}

static string toUpper(string s) {
    for (char& ch : s) ch = (char)toupper((unsigned char)ch);
    return s;
}

// Student ID: "TP" + 6 digits (auto-uppercased).
static bool promptID(string& id) {
    while (true) {
        if (!askLine("  Student ID (e.g. TP123456): ", id)) return false;
        id = toUpper(id);
        if (isValidID(id)) return true;
        cout << "    -> Invalid. Must be 'TP' followed by exactly 6 digits (e.g. TP123456).\n";
    }
}

// Full name: letters/spaces/-/' only, at least one letter, length >= 2.
static bool promptName(string& name) {
    while (true) {
        if (!askLine("  Full Name: ", name)) return false;
        bool ok = (name.size() >= 2);
        bool hasLetter = false;
        for (char c : name) {
            if (isalpha((unsigned char)c)) hasLetter = true;
            else if (!(c == ' ' || c == '-' || c == '\'')) { ok = false; break; }
        }
        if (ok && hasLetter) return true;
        cout << "    -> Invalid. Use letters, spaces, - or ' only (e.g. Ali bin Ahmad).\n";
    }
}

// Programme code: must exist in programmes.csv (auto-uppercased).
static bool promptProgramme(string& prog, const ProgrammeList& progs, bool check) {
    while (true) {
        if (!askLine("  Programme code (e.g. CT102): ", prog)) return false;
        prog = toUpper(prog);
        if (!check) return true;                  // programmes.csv missing -> accept
        if (progs.isValidCode(prog)) return true;
        cout << "    -> Unknown programme code '" << prog << "'.\n";
        progs.printCodes();
    }
}

// Year of study: whole number 1-4 only.
static bool promptYear(int& year) {
    while (true) {
        string s;
        if (!askLine("  Year of Study (1-4): ", s)) return false;
        try {
            size_t pos;
            int v = stoi(s, &pos);
            if (pos == s.size() && v >= 1 && v <= 4) { year = v; return true; }
        }
        catch (...) {}
        cout << "    -> Invalid. Enter a whole number from 1 to 4.\n";
    }
}

// CGPA: number 0.00 - 4.00 only.
static bool promptCGPA(double& cgpa) {
    while (true) {
        string s;
        if (!askLine("  CGPA (0.00 - 4.00): ", s)) return false;
        try {
            size_t pos;
            double v = stod(s, &pos);
            if (pos == s.size() && v >= 0.0 && v <= 4.0) { cgpa = v; return true; }
        }
        catch (...) {}
        cout << "    -> Invalid. Enter a number from 0.00 to 4.00.\n";
    }
}

// Contact: country code +60 is fixed; user types exactly 9 more digits.
static bool promptContact(string& contact) {
    while (true) {
        string s;
        if (!askLine("  Contact number  +60 ", s)) return false;
        if (s.size() == 9 && isAllDigits(s)) { contact = "+60" + s; return true; }
        cout << "    -> Invalid. Enter exactly 9 digits after +60 (e.g. 123456789).\n";
    }
}

// =====================================================================
void runMenu() {
    StudentArray arr;
    ProgrammeList programmes;

    printWelcome();

    int pc = loadProgrammes(programmes, "programmes.csv", true);
    bool checkProgramme = (pc > 0);

    // ---- FIRST MENU: pick a dataset, or exit the whole application ----
    while (true) {
        int sel = datasetMenu(arr, true);
        if (sel == 0) break;                       // 0 here closes the program

        // ---- SECOND MENU: operate on the loaded dataset ----
        bool backToFirst = false;
        while (!backToFirst) {
            printMenu(arr.size());
            string choice;
            if (!getline(cin, choice)) return;     // end-of-input -> end program
            choice = trim(choice);

            if (choice == "0") {                   // 0 here returns to the first menu
                cout << "  Returning to the dataset menu...\n";
                backToFirst = true;
            }

            else if (choice == "1") {              // ADD (per-field validation)
                cout << "  -- Add a new student  (type 'cancel' at any prompt to abort) --\n";
                Student s;
                if (!promptID(s.id)) { cout << "  Add cancelled.\n"; continue; }
                if (arr.searchLinearByID(s.id) != -1) {
                    cout << "  REJECTED: a student with ID " << s.id << " already exists.\n";
                    continue;
                }
                if (!promptName(s.name)) { cout << "  Add cancelled.\n"; continue; }
                if (!promptProgramme(s.programme, programmes, checkProgramme)) { cout << "  Add cancelled.\n"; continue; }
                if (!promptYear(s.year)) { cout << "  Add cancelled.\n"; continue; }
                if (!promptCGPA(s.cgpa)) { cout << "  Add cancelled.\n"; continue; }
                if (!promptContact(s.contact)) { cout << "  Add cancelled.\n"; continue; }

                if (arr.addStudent(s, false)) cout << "  OK: student added (" << s.id << ", " << s.name << ").\n";
                else cout << "  REJECTED: could not add the record.\n";
            }

            else if (choice == "2") {              // DELETE
                string id;
                if (!askLine("  Student ID to delete (or 'cancel'): ", id)) {
                    cout << "  Delete cancelled.\n";
                    continue;
                }
                if (arr.deleteByID(toUpper(id))) cout << "  OK: deleted.\n";
                else cout << "  NOT FOUND: no student with that ID.\n";
            }

            else if (choice == "3") {              // LINEAR SEARCH by ID
                string id; cout << "  Student ID: "; getline(cin, id);
                int pos = arr.searchLinearByID(toUpper(trim(id)));
                if (pos == -1) cout << "  NOT FOUND.\n";
                else {
                    Student s = arr.get(pos);
                    string pname = programmes.nameOf(s.programme);
                    cout << "  FOUND at index " << pos << ": " << s.id << " | " << s.name
                        << " | " << s.programme;
                    if (pname != "") cout << " (" << pname << ")";
                    cout << " | CGPA " << fixed << setprecision(2) << s.cgpa << "\n";
                }
            }

            else if (choice == "4") {              // LINEAR SEARCH by name
                string name; cout << "  Full name: "; getline(cin, name);
                int pos = arr.searchLinearByName(trim(name));
                if (pos == -1) cout << "  NOT FOUND.\n";
                else cout << "  FOUND at index " << pos << ".\n";
            }

            else if (choice == "5") {              // BINARY SEARCH by ID
                if (arr.isEmpty()) { cout << "  List is empty.\n"; continue; }
                string id; cout << "  Student ID: "; getline(cin, id);
                arr.sortByID();
                int pos = arr.searchBinaryByID(toUpper(trim(id)));
                if (pos == -1) cout << "  NOT FOUND.\n";
                else cout << "  FOUND at index " << pos << " (binary search; list now ID-sorted).\n";
            }

            else if (choice == "6") {              // MERGE SORT
                if (arr.isEmpty()) { cout << "  Nothing to sort.\n"; continue; }
                arr.mergeSortByCGPA();
                cout << "  Sorted by CGPA (Merge Sort), lowest first:\n";
                arr.display(20);
            }

            else if (choice == "7") {              // QUICK SORT
                if (arr.isEmpty()) { cout << "  Nothing to sort.\n"; continue; }
                arr.quickSortByCGPA();
                cout << "  Sorted by CGPA (Quick Sort, 3-way), lowest first:\n";
                arr.display(20);
            }

            else if (choice == "8") arr.display(20);   // DISPLAY

            else if (choice == "9") {              // COUNT + MEMORY
                cout << "  Count: " << arr.size()
                    << "  |  Approx memory: " << fixed << setprecision(2)
                    << arr.approxMemoryKB() << " KB\n";
            }

            else if (choice == "10") datasetMenu(arr, false);  // reload, stay here

            else if (choice == "11") runMeasurements();

            else cout << "  Invalid choice. Please enter a number between 0 and 11.\n";
        }
    }
    cout << "\nThank you for using the Student Records System. Goodbye!\n";
}