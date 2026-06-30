#include "StudentArray.h"
#include <iostream>
#include <iomanip>
using namespace std;

// ---- constructor / destructor ----
StudentArray::StudentArray() {
    capacity = 100;
    count = 0;
    data = new Student[capacity];
}
StudentArray::~StudentArray() {
    delete[] data;
}

// ---- private helpers ----
void StudentArray::swapRecords(int i, int j) {
    Student temp = data[i];
    data[i] = data[j];
    data[j] = temp;
}

void StudentArray::growIfFull() {
    if (count < capacity) return;
    capacity = capacity * 2;
    Student* bigger = new Student[capacity];
    for (int i = 0; i < count; i++) bigger[i] = data[i];
    delete[] data;
    data = bigger;
}

// ---- Merge Sort by CGPA (smallest first) ----
void StudentArray::mergeByCGPA(int left, int mid, int right, Student* temp) {
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        if (data[i].cgpa <= data[j].cgpa) temp[k++] = data[i++];
        else                              temp[k++] = data[j++];
    }
    while (i <= mid)   temp[k++] = data[i++];
    while (j <= right) temp[k++] = data[j++];
    for (int x = left; x <= right; x++) data[x] = temp[x];
}
void StudentArray::mergeSortCGPA(int left, int right, Student* temp) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    mergeSortCGPA(left, mid, temp);
    mergeSortCGPA(mid + 1, right, temp);
    mergeByCGPA(left, mid, right, temp);
}

// ---- Merge Sort by ID (to prepare for Binary Search) ----
void StudentArray::mergeByID(int left, int mid, int right, Student* temp) {
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        if (data[i].id <= data[j].id) temp[k++] = data[i++];
        else                          temp[k++] = data[j++];
    }
    while (i <= mid)   temp[k++] = data[i++];
    while (j <= right) temp[k++] = data[j++];
    for (int x = left; x <= right; x++) data[x] = temp[x];
}
void StudentArray::mergeSortIDHelper(int left, int right, Student* temp) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    mergeSortIDHelper(left, mid, temp);
    mergeSortIDHelper(mid + 1, right, temp);
    mergeByID(left, mid, right, temp);
}

// ---- Quick Sort by CGPA (3-way partition, smallest first) ----
// CGPA has only a few hundred possible values, so the data has MANY
// repeated values. A normal quicksort partition handles duplicates poorly
// and degrades towards O(n^2). This 3-way version splits the range into
// ( < pivot ), ( == pivot ) and ( > pivot ) and only recurses on the
// "less" and "greater" groups, keeping Quick Sort at O(n log n).
void StudentArray::quickSortCGPA(int low, int high) {
    if (low >= high) return;
    double pivot = data[(low + high) / 2].cgpa;
    int lt = low, gt = high, i = low;
    while (i <= gt) {
        if (data[i].cgpa < pivot) { swapRecords(lt, i); lt++; i++; }
        else if (data[i].cgpa > pivot) { swapRecords(i, gt); gt--; }
        else { i++; }
    }
    quickSortCGPA(low, lt - 1);
    quickSortCGPA(gt + 1, high);
}

// ---- simple getters ----
int  StudentArray::size() const { return count; }
bool StudentArray::isEmpty() const { return count == 0; }
Student StudentArray::get(int index) const { return data[index]; }
void StudentArray::clear() { count = 0; }

// ---- ADD ----
bool StudentArray::addStudent(const Student& s, bool checkDuplicate) {
    if (s.cgpa < 0.0 || s.cgpa > 4.0) return false;          // invalid CGPA
    if (checkDuplicate && searchLinearByID(s.id) != -1) return false; // duplicate
    growIfFull();
    data[count] = s;
    count++;
    return true;
}

// ---- DELETE by Student ID ----
bool StudentArray::deleteByID(const string& id) {
    int pos = searchLinearByID(id);
    if (pos == -1) return false;
    for (int i = pos; i < count - 1; i++) data[i] = data[i + 1];  // shift left
    count--;
    return true;
}

// ---- LINEAR SEARCH ----
int StudentArray::searchLinearByID(const string& id) const {
    for (int i = 0; i < count; i++)
        if (data[i].id == id) return i;
    return -1;
}
int StudentArray::searchLinearByName(const string& name) const {
    for (int i = 0; i < count; i++)
        if (data[i].name == name) return i;
    return -1;
}

// ---- BINARY SEARCH by ID (array must be sorted by ID first) ----
int StudentArray::searchBinaryByID(const string& id) const {
    int low = 0, high = count - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (data[mid].id == id) return mid;
        else if (data[mid].id < id) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

// ---- public SORT entry points ----
void StudentArray::mergeSortByCGPA() {
    if (count < 2) return;
    Student* temp = new Student[count];
    mergeSortCGPA(0, count - 1, temp);
    delete[] temp;
}
void StudentArray::quickSortByCGPA() {
    if (count < 2) return;
    quickSortCGPA(0, count - 1);
}
void StudentArray::sortByID() {
    if (count < 2) return;
    Student* temp = new Student[count];
    mergeSortIDHelper(0, count - 1, temp);
    delete[] temp;
}

// ---- DISPLAY ----
void StudentArray::display(int maxRows) const {
    if (isEmpty()) { cout << "  (no records to display)\n"; return; }
    cout << left << setw(12) << "StudentID" << setw(22) << "Name"
        << setw(8) << "Prog" << setw(6) << "Year"
        << setw(7) << "CGPA" << "Contact\n";
    cout << "----------------------------------------------------------------------\n";
    int rows = count;
    if (maxRows >= 0 && maxRows < count) rows = maxRows;
    for (int i = 0; i < rows; i++) {
        cout << left << setw(12) << data[i].id
            << setw(22) << data[i].name
            << setw(8) << data[i].programme
            << setw(6) << data[i].year
            << setw(7) << fixed << setprecision(2) << data[i].cgpa
            << data[i].contact << "\n";
    }
    if (rows < count) cout << "  ... and " << (count - rows) << " more records\n";
}

// Sum of CGPA - used to time a full traversal without slow console printing.
double StudentArray::sumOfCGPA() const {
    double total = 0;
    for (int i = 0; i < count; i++) total += data[i].cgpa;
    return total;
}

// Rough memory estimate (KB): the buffer plus the text inside the strings.
double StudentArray::approxMemoryKB() const {
    long bytes = (long)capacity * sizeof(Student);
    for (int i = 0; i < count; i++)
        bytes += data[i].id.size() + data[i].name.size()
        + data[i].programme.size() + data[i].contact.size();
    return bytes / 1024.0;
}
