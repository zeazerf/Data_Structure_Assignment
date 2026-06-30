#pragma once
#include "StudentArray.h"
#include <string>
using namespace std;

string trim(const string& s);   // strip spaces/tabs and Windows \r

// Load a CSV file into the array (clears it first). Skips the header row
// and any malformed lines. Returns records loaded, or -1 if file missing.
int loadFile(StudentArray& arr, const string& filename, bool showMessage = true);
