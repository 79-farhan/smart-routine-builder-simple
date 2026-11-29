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
//  PART A: LINKED LIST  (list of all classes)
//  Operations: insert, delete, search, update, traverse
// ============================================================
struct Node {
    ClassInfo data;
    Node* next;
};

Node* head = nullptr;  // start of the list (nullptr means empty)
int nextId = 1;        // next id to give to a new class

// Print one class on one line
void printClass(const ClassInfo& c) {
    cout << "  [" << c.id << "] " << c.course << " | teacher: " << c.teacher
         << " | room: " << c.room << " | ";
    if (c.placed) cout << "placed on " << DAY_NAME[c.day] << " " << SLOT_TIME[c.slot];
    else cout << "not placed";
    cout << "\n";
}

// SEARCH by id. Returns pointer to the class, or nullptr if not found.
ClassInfo* findById(int id) {
    for (Node* cur = head; cur != nullptr; cur = cur->next)
        if (cur->data.id == id) return &cur->data;
    return nullptr;
}

// SEARCH by course code. Returns pointer to the class, or nullptr.
ClassInfo* findByCourse(const string& course) {
    for (Node* cur = head; cur != nullptr; cur = cur->next)
        if (cur->data.course == course) return &cur->data;
    return nullptr;
}

// INSERT at the end of the list. Rejects a duplicate course code.
bool insertClass(const ClassInfo& info) {
    if (findByCourse(info.course) != nullptr) {
        cout << "Duplicate: class " << info.course << " already exists.\n";
        return false;
    }
    Node* n = new Node;
    n->data = info;
    n->next = nullptr;
    if (head == nullptr) {
        head = n;
    } else {
        Node* cur = head;
        while (cur->next != nullptr) cur = cur->next;  // walk to the last node
        cur->next = n;
    }
    return true;
}

// DELETE by id. Returns false if the class is not found.
bool deleteClass(int id) {
    Node* cur = head;
    Node* prev = nullptr;
    while (cur != nullptr && cur->data.id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) return false;           // not found
    if (prev == nullptr) head = cur->next;      // deleting the first node
    else prev->next = cur->next;                // skip over the node
    delete cur;
    return true;
}

// UPDATE teacher and room of a class (found by id)
bool updateClass(int id, const string& teacher, const string& room) {
    ClassInfo* c = findById(id);
    if (c == nullptr) return false;
    c->teacher = teacher;
    c->room = room;
    return true;
}

// TRAVERSE: print every class
void showAllClasses() {
    if (head == nullptr) {
        cout << "No classes yet.\n";
        return;
    }
    cout << "All classes:\n";
    for (Node* cur = head; cur != nullptr; cur = cur->next) printClass(cur->data);
}

// Free all nodes (called once when the program ends)
void freeList() {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}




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
