/*
========================================================================
  CT077-3-2-DSTR  Lab Work #1 — Individual Code Submission
  Member B : Afaz  (TP085984)
  Part      : Part A — Array-based (dynamic array)
  Sorting   : Merge Sort (assigned)  +  Quick Sort 3-way (comparison)
  Searching : Linear Search  +  Binary Search (by Student ID)
========================================================================

  This is the MAIN / entry-point file. The program is split into modules
  to keep each file short and focused:

     Student.h           - the Student record (struct)
     Validation.h/.cpp   - input validation rules
     StudentArray.h/.cpp - the dynamic-array class + sorts + searches
     CsvLoader.h/.cpp     - reading the dataset CSV files
     Measurement.h/.cpp  - timing every operation (Big-O analysis)
     Menu.h/.cpp         - the interactive menu (for the demo video)
     TP085984_Afaz_CT077_LW1.cpp - this file (main)

  No built-in containers used (<vector>/<list>/<array>/<algorithm>).
  The array, swap, both sorts and both searches are all written by hand.

  COMPILE (command line):
     g++ -O2 -std=c++17 *.cpp -o student_array
     ./student_array              (interactive menu)
     ./student_array --benchmark   (run measurements then exit)

  COMPILE (Visual Studio):
     Empty C++ project. Add all .cpp under "Source Files" and all .h under
     "Header Files". Put the CSV files in the project folder. Build in
     Release/x64 and run with Ctrl+F5. (Use menu option 11 to measure.)
========================================================================
*/

#include "Menu.h"
#include "Measurement.h"
#include <iostream>
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
    if (argc > 1 && string(argv[1]) == "--benchmark") {
        runMeasurements();
    }
    else {
        runMenu();          // shows the welcome banner + dataset picker
    }
    return 0;
}
