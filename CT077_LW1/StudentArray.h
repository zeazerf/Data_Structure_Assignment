#pragma once
#include "Student.h"

// ---------------------------------------------------------------------
// Dynamic array of Student records, built from scratch (no std::vector).
// It starts with a small capacity and DOUBLES it whenever the array
// becomes full, which keeps Add at amortised O(1).
// (This header declares the interface; the code is in StudentArray.cpp)
// ---------------------------------------------------------------------
class StudentArray {
private:
    Student* data;      // heap buffer holding the records
    int capacity;       // how many records we currently have room for
    int count;          // how many records are actually stored

    void swapRecords(int i, int j);   // hand-written swap (no <algorithm>)
    void growIfFull();                // double the capacity when full

    // Merge Sort by CGPA
    void mergeByCGPA(int left, int mid, int right, Student* temp);
    void mergeSortCGPA(int left, int right, Student* temp);

    // Merge Sort by ID (used to prepare the array for Binary Search)
    void mergeByID(int left, int mid, int right, Student* temp);
    void mergeSortIDHelper(int left, int right, Student* temp);

    // Quick Sort by CGPA (3-way partition, handles duplicate CGPAs)
    void quickSortCGPA(int low, int high);

public:
    StudentArray();
    ~StudentArray();

    int  size() const;
    bool isEmpty() const;
    Student get(int index) const;
    void clear();

    // Core operations required by the assignment
    bool addStudent(const Student& s, bool checkDuplicate = true);
    bool deleteByID(const string& id);
    int  searchLinearByID(const string& id) const;
    int  searchLinearByName(const string& name) const;
    int  searchBinaryByID(const string& id) const;   // array must be ID-sorted

    void mergeSortByCGPA();      // assigned sort
    void quickSortByCGPA();      // comparison sort (3-way)
    void sortByID();             // prepares data for binary search

    void   display(int maxRows = -1) const;
    double sumOfCGPA() const;    // used to time a full traversal
    double approxMemoryKB() const;
};
