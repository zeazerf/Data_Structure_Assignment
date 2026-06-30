#include "Measurement.h"
#include "StudentArray.h"
#include "CsvLoader.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <string>
using namespace std;

// time between two clock readings, in microseconds
static long long microsBetween(chrono::high_resolution_clock::time_point a,
    chrono::high_resolution_clock::time_point b) {
    return chrono::duration_cast<chrono::microseconds>(b - a).count();
}

// one result row for one dataset size
struct Row {
    int    n;
    double add, del, linID, linName, binID, merge, quick, display;
    double memKB;
};

static Row measureFile(const string& filename) {
    Row r{};
    StudentArray arr;
    int n = loadFile(arr, filename, false);
    r.n = (n < 0) ? 0 : n;
    if (n <= 0) return r;

    // Fast operations are repeated REPEAT times and averaged, because a
    // single call is faster than the clock can measure. "volatile" stops
    // the compiler from optimising the timing loops away.
    const int REPEAT = 1000;
    chrono::high_resolution_clock::time_point t1, t2;

    // Display All (full traversal)
    t1 = chrono::high_resolution_clock::now();
    volatile double sink = 0;
    for (int k = 0; k < REPEAT; k++) sink = sink + arr.sumOfCGPA();
    t2 = chrono::high_resolution_clock::now();
    r.display = (double)microsBetween(t1, t2) / REPEAT;

    // Linear Search by ID (worst case: last record)
    string lastID = arr.get(n - 1).id;
    t1 = chrono::high_resolution_clock::now();
    volatile int f1 = 0;
    for (int k = 0; k < REPEAT; k++) f1 = f1 + arr.searchLinearByID(lastID);
    t2 = chrono::high_resolution_clock::now();
    r.linID = (double)microsBetween(t1, t2) / REPEAT;

    // Linear Search by Name (worst case: a name that does NOT exist, so the
    // search must scan every record - names are not unique, so using a real
    // name could stop early at a duplicate and under-measure the cost)
    string missingName = "ZZ_No_Such_Name_ZZ";
    t1 = chrono::high_resolution_clock::now();
    volatile int f2 = 0;
    for (int k = 0; k < REPEAT; k++) f2 = f2 + arr.searchLinearByName(missingName);
    t2 = chrono::high_resolution_clock::now();
    r.linName = (double)microsBetween(t1, t2) / REPEAT;

    // Add (append one record)
    Student probe = { "TP000000", "Probe Student", "CT101", 2, 3.50, "012-0000000" };
    t1 = chrono::high_resolution_clock::now();
    for (int k = 0; k < REPEAT; k++) arr.addStudent(probe, false);
    t2 = chrono::high_resolution_clock::now();
    r.add = (double)microsBetween(t1, t2) / REPEAT;

    // Merge Sort by CGPA (fresh copy)
    {
        StudentArray a; loadFile(a, filename, false);
        t1 = chrono::high_resolution_clock::now();
        a.mergeSortByCGPA();
        t2 = chrono::high_resolution_clock::now();
        r.merge = (double)microsBetween(t1, t2);
    }

    // Quick Sort by CGPA (fresh copy)
    {
        StudentArray a; loadFile(a, filename, false);
        t1 = chrono::high_resolution_clock::now();
        a.quickSortByCGPA();
        t2 = chrono::high_resolution_clock::now();
        r.quick = (double)microsBetween(t1, t2);
    }

    // Delete by ID (fresh copy, delete 10 spread-out records, average)
    {
        StudentArray a; loadFile(a, filename, false);
        string victims[10];
        for (int k = 0; k < 10; k++) victims[k] = a.get((n / 10) * k).id;
        t1 = chrono::high_resolution_clock::now();
        for (int k = 0; k < 10; k++) a.deleteByID(victims[k]);
        t2 = chrono::high_resolution_clock::now();
        r.del = (double)microsBetween(t1, t2) / 10.0;
    }

    // Binary Search by ID (fresh copy, sort by ID first, then search)
    {
        StudentArray a; loadFile(a, filename, false);
        a.sortByID();                       // precondition: sorted by ID
        string target = a.get(n - 1).id;
        t1 = chrono::high_resolution_clock::now();
        volatile int f3 = 0;
        for (int k = 0; k < REPEAT; k++) f3 = f3 + a.searchBinaryByID(target);
        t2 = chrono::high_resolution_clock::now();
        r.binID = (double)microsBetween(t1, t2) / REPEAT;
    }

    r.memKB = arr.approxMemoryKB();
    return r;
}

void runMeasurements() {
    string files[4] = { "students_500.csv", "students_2000.csv",
                        "students_8000.csv", "students_30000.csv" };
    Row rows[4];
    cout << "\n  Running measurements across all 4 datasets, please wait...\n";
    measureFile(files[0]);                     // warm-up pass (result discarded)
    for (int i = 0; i < 4; i++) rows[i] = measureFile(files[i]);

    cout << "\n=================================================================================\n";
    cout << "  PERFORMANCE MEASUREMENTS - Array (Merge Sort + Quick Sort)\n";
    cout << "  All times in microseconds (us), measured with C++ <chrono>\n";
    cout << "=================================================================================\n";
    cout << fixed << setprecision(3);
    cout << left << setw(26) << "  Operation"
        << right << setw(12) << "n=500" << setw(12) << "n=2000"
        << setw(12) << "n=8000" << setw(13) << "n=30000" << "\n";
    cout << "  -----------------------------------------------------------------------------\n";

    auto line = [&](const string& label, double Row::* field) {
        cout << "  " << left << setw(24) << label << right;
        for (int i = 0; i < 4; i++) {
            if (rows[i].n == 0) cout << setw(12) << "N/A";
            else cout << setw(12) << rows[i].*field;
        }
        cout << "\n";
        };
    line("Add (append)", &Row::add);
    line("Delete by ID", &Row::del);
    line("Search by ID (Linear)", &Row::linID);
    line("Search by Name (Lin.)", &Row::linName);
    line("Search by ID (Binary)", &Row::binID);
    line("Sort by CGPA (Merge)", &Row::merge);
    line("Sort by CGPA (Quick)", &Row::quick);
    line("Display All", &Row::display);

    cout << "  -----------------------------------------------------------------------------\n";
    cout << "  " << left << setw(24) << "Approx. memory (KB)" << right;
    for (int i = 0; i < 4; i++) {
        if (rows[i].n == 0) cout << setw(12) << "N/A";
        else cout << setw(12) << rows[i].memKB;
    }
    cout << "\n=================================================================================\n";
    cout << "  Confirm Big-O: divide the n=2000 time by the n=500 time.\n";
    cout << "    ~4x -> O(n)   |   ~5x -> O(n log n)   |   ~16x -> O(n^2)   |   ~1x -> O(log n)\n";
    cout << "=================================================================================\n";
}
