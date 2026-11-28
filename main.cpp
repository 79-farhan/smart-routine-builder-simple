// ============================================================
//  Smart Class Routine Builder (simple version, one section)
//  CSE 2103 Data Structures Lab Project
//
//  Build:  g++ -std=c++17 main.cpp -o main
//  Run:    ./main        (Windows: main.exe)
//
//  Data structures (all hand-written, no STL containers):
//    Part A  singly linked list   -> list of all classes
//    Part B  2D array             -> the weekly routine (days x slots)
//    Part C  array-based stack    -> undo history
//
//  The file is split into 3 parts so 3 people can work separately.
//  Part A is used by B and C, and B is used by C, so the order
//  in the file matters. Do not move the parts around.
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
using namespace std;

// ------------------------------------------------------------
//  SHARED: constants and the ClassInfo struct (everyone uses this)
// ------------------------------------------------------------
const int DAYS = 5;        // Sun to Thu
const int SLOTS = 6;       // 6 slots of 75 min per day
const int MAX_BUSY = 50;   // how many "busy elsewhere" entries we keep
const int MAX_UNDO = 100;  // size of the undo stack

const string DAY_NAME[DAYS] = {"Sun", "Mon", "Tue", "Wed", "Thu"};
const string SLOT_TIME[SLOTS] = {"09:00-10:15", "10:15-11:30", "11:30-12:45",
                                 "13:15-14:30", "14:30-15:45", "15:45-17:00"};

struct ClassInfo {
    int id;          // unique number, given automatically
    string course;   // course code, e.g. CSE2103 (unique, no spaces)
    string teacher;  // e.g. Rahman (no spaces)
    string room;     // e.g. R101 (no spaces)
    bool placed;     // is it placed in the routine?
    int day;         // 0..4 if placed, else -1
    int slot;        // 0..5 if placed, else -1
};


// ============================================================
//  PART A: LINKED LIST  (list of all classes)  -> paste here
// ============================================================


// ============================================================
//  PART B: 2D ARRAY  (the weekly routine)  -> paste here
// ============================================================


// ============================================================
//  PART C: STACK (undo) + MENU  -> paste here
// ============================================================


int main() {
    cout << "Skeleton OK\n";
    return 0;
}
