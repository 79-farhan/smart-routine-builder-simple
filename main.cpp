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
//  PART B: 2D ARRAY  (the weekly routine)
//  routine[day][slot] holds a class id, or 0 if the slot is empty.
//  Operations: place (insert), remove (delete), search (findClash,
//  showRoutine), move (update, done in Part C), traverse (showRoutine)
//
//  Note: this routine is for ONE section, so two classes can never
//  share a slot. Teacher and room clashes come from the "busy list":
//  slots where a teacher or room is already used by another section.
// ============================================================
int routine[DAYS][SLOTS];

struct Busy {
    string name;  // a teacher name or a room name
    int day;
    int slot;
};
Busy busyList[MAX_BUSY];
int busyCount = 0;

// Set every slot to empty
void initRoutine() {
    for (int d = 0; d < DAYS; d++)
        for (int s = 0; s < SLOTS; s++) routine[d][s] = 0;
}

// Remember that a teacher or room is busy elsewhere in this slot
bool markBusy(const string& name, int day, int slot) {
    if (busyCount == MAX_BUSY) {
        cout << "Busy list is full.\n";
        return false;
    }
    busyList[busyCount].name = name;
    busyList[busyCount].day = day;
    busyList[busyCount].slot = slot;
    busyCount++;
    return true;
}

bool isBusy(const string& name, int day, int slot) {
    for (int i = 0; i < busyCount; i++)
        if (busyList[i].name == name && busyList[i].day == day && busyList[i].slot == slot)
            return true;
    return false;
}

// Returns "" if the class fits in this slot, otherwise the reason it does not
string findClash(const ClassInfo& c, int day, int slot) {
    if (routine[day][slot] != 0) return "slot already taken by another class (section clash)";
    if (isBusy(c.teacher, day, slot)) return "teacher " + c.teacher + " is busy in this slot (teacher clash)";
    if (isBusy(c.room, day, slot)) return "room " + c.room + " is busy in this slot (room clash)";
    return "";
}
   

   // PLACE a class in the routine. Returns false if it cannot be placed.
bool placeClass(ClassInfo& c, int day, int slot) {
    if (c.placed) {
        cout << c.course << " is already placed. Use Move instead.\n";
        return false;
    }
    string reason = findClash(c, day, slot);
    if (reason != "") {
        cout << "Cannot place " << c.course << ": " << reason << ".\n";
        return false;
    }
    routine[day][slot] = c.id;
    c.placed = true;
    c.day = day;
    c.slot = slot;
    return true;
}

// REMOVE a class from the routine (the class stays in the list)
void removeFromRoutine(ClassInfo& c) {
    if (!c.placed) return;
    routine[c.day][c.slot] = 0;
    c.placed = false;
    c.day = -1;
    c.slot = -1;
}

  

// Idle gaps in one day = empty slots between the first and last class
int gapsInDay(int day) {
    int first = -1, last = -1;
    for (int s = 0; s < SLOTS; s++) {
        if (routine[day][s] != 0) {
            if (first == -1) first = s;
            last = s;
        }
    }
    if (first == -1) return 0;  // no classes that day
    int gaps = 0;
    for (int s = first; s <= last; s++)
        if (routine[day][s] == 0) gaps++;
    return gaps;
}

int gapsInWeek() {
    int total = 0;
    for (int d = 0; d < DAYS; d++) total += gapsInDay(d);
    return total;
}

void showGaps() {
    cout << "Idle gaps (empty slots between classes):\n";
    for (int d = 0; d < DAYS; d++)
        cout << "  " << DAY_NAME[d] << ": " << gapsInDay(d) << "\n";
    cout << "  Whole week: " << gapsInWeek() << "\n";
}

// TRAVERSE: print the weekly table
void showRoutine() {
    cout << "\n" << left << setw(13) << "Time";
    for (int d = 0; d < DAYS; d++) cout << setw(12) << DAY_NAME[d];
    cout << "\n" << string(13 + 12 * DAYS, '-') << "\n";
    for (int s = 0; s < SLOTS; s++) {
        cout << setw(13) << SLOT_TIME[s];
        for (int d = 0; d < DAYS; d++) {
            if (routine[d][s] == 0) {
                cout << setw(12) << "-";
            } else {
                ClassInfo* c = findById(routine[d][s]);
                cout << setw(12) << c->course.substr(0, 11);
            }
        }
        cout << "\n";
        if (s == 2) cout << "  (30 min break)\n";
    }
    cout << "\n";
}

// ============================================================
//  PART C: STACK (undo) + MENU
//  Stack operations: push, pop, peek (top), traverse (history)
// ============================================================
const int ACT_ADD = 1;     // a class was added
const int ACT_DELETE = 2;  // a class was deleted
const int ACT_PLACE = 3;   // a class was placed in the routine
const int ACT_REMOVE = 4;  // a class was removed from the routine
const int ACT_MOVE = 5;    // a class was moved to another slot

struct Action {
    int type;
    ClassInfo info;  // copy of the class (for ADD/PLACE: after the action,
                     // for DELETE/REMOVE/MOVE: before the action)
};

Action undoStack[MAX_UNDO];
int top = -1;  // index of the top item, -1 means the stack is empty

// PUSH
bool pushAction(int type, const ClassInfo& info) {
    if (top == MAX_UNDO - 1) {
        cout << "(Undo history is full, this action cannot be undone.)\n";
        return false;
    }
    top++;
    undoStack[top].type = type;
    undoStack[top].info = info;
    return true;
}

// POP. Returns false if the stack is empty.
bool popAction(Action& out) {
    if (top == -1) return false;
    out = undoStack[top];
    top--;
    return true;
}

string actionName(int type) {
    if (type == ACT_ADD) return "Added";
    if (type == ACT_DELETE) return "Deleted";
    if (type == ACT_PLACE) return "Placed";
    if (type == ACT_REMOVE) return "Removed from routine";
    return "Moved";
}

// TRAVERSE + PEEK: show history, newest first
void showUndoHistory() {
    if (top == -1) {
        cout << "Undo history is empty.\n";
        return;
    }
    cout << "Undo history (newest first):\n";
    for (int i = top; i >= 0; i--) {
        cout << "  " << actionName(undoStack[i].type) << " " << undoStack[i].info.course;
        if (i == top) cout << "   <- next undo";
        cout << "\n";
    }
}

// Undo the most recent action
void undoLast() {
    Action a;
    if (!popAction(a)) {
        cout << "Nothing to undo.\n";
        return;
    }
    if (a.type == ACT_ADD) {
        ClassInfo* c = findById(a.info.id);
        if (c != nullptr) {
            removeFromRoutine(*c);
            deleteClass(a.info.id);
        }
    } else if (a.type == ACT_DELETE) {
        ClassInfo restored = a.info;
        restored.placed = false;
        restored.day = -1;
        restored.slot = -1;
        insertClass(restored);
        if (a.info.placed) {
            ClassInfo* c = findById(a.info.id);
            if (c != nullptr) placeClass(*c, a.info.day, a.info.slot);
        }
    } else if (a.type == ACT_PLACE) {
        ClassInfo* c = findById(a.info.id);
        if (c != nullptr) removeFromRoutine(*c);
    } else if (a.type == ACT_REMOVE || a.type == ACT_MOVE) {
        ClassInfo* c = findById(a.info.id);
        if (c != nullptr) {
            removeFromRoutine(*c);                  // does nothing if not placed
            placeClass(*c, a.info.day, a.info.slot);  // back to the old slot
        }
    }
    cout << "Undone: " << actionName(a.type) << " " << a.info.course << "\n";
}




int main() {
    cout << "Skeleton OK\n";
    return 0;
}
