# Smart Class Routine Builder

CSE 2103 Data Structures Lab Project, Varendra University.

A console program in C++ that builds a weekly class routine for one section. It rejects clashes, counts idle gaps, and lets you undo mistakes.

## Team

| Member | GitHub | Part |
|---|---|---|
| MD Sumon Ali | [@sabbirhasansumon3738-design] | A |
| Md Minhazul Abedin | [@minhazulul-github] | B |
| Ahmed Farhan Hasan | [@79-farhan] | C |

## Data structures

All structures are written by hand. No STL containers are used (`std::string` is used only for text).

| Structure | Used for | Part |
|---|---|---|
| Singly linked list | List of all classes | A |
| 2D array (days x slots) | Weekly routine | B |
| Stack (array based) | Undo history | C |

## Features

- Add, delete, update, search and list classes
- Place, remove and move a class in the routine
- Clash detection: slot already taken, teacher busy, room busy
- Idle gap counter per day and for the whole week
- Weekly routine table
- Undo for add, delete, place, remove and move, plus an undo history view

## Routine layout

- Days: Sunday to Thursday
- Slots: 6 per day, 75 minutes each, with a 30 minute break after slot 3
- One section only for now. Teacher and room clashes are checked against a "busy list", which stands in for classes of other sections.

## How to compile and run

```
g++ -std=c++17 main.cpp -o main
```

- Windows: `.\main`
- Linux or WSL: `./main`

Tip: choose menu option 14 to load sample classes, so you do not have to type everything.

## Menu

| No. | Action | No. | Action |
|---|---|---|---|
| 1 | Add class | 8 | Move class |
| 2 | Delete class | 9 | Mark teacher or room busy |
| 3 | Update class | 10 | Show routine |
| 4 | Search class | 11 | Show idle gaps |
| 5 | Show all classes | 12 | Undo |
| 6 | Place class | 13 | Show undo history |
| 7 | Remove from routine | 14 | Load sample classes |

Course codes, teacher names and room names are typed without spaces, for example `CSE2104`, `Rahman`, `R101`.

## Project files

- `main.cpp` : the whole program, in three parts (A, B, C)
- `README.md` : this file
- `.gitignore` : keeps compiled files out of the repo

## Sample run

The menu is printed after every action. It is shown once here to keep the sample short.

```
PS D:\projects\smart-routine-builder-simple> git pull                       
Already up to date.
PS D:\projects\smart-routine-builder-simple> g++ -std=c++17 main.cpp -o main
PS D:\projects\smart-routine-builder-simple> .\main

===== Smart Class Routine Builder =====
 1. Add class            8. Move class
 2. Delete class         9. Mark teacher/room busy
 3. Update class        10. Show routine
 4. Search class        11. Show idle gaps
 5. Show all classes    12. Undo
 6. Place class         13. Show undo history
 7. Remove from routine 14. Load sample classes
 0. Exit
Choose: 14
Sample classes loaded.

Choose: 5
All classes:
  [1] CSE2103 | teacher: Rahman | room: R101 | not placed
  [2] CSE2105 | teacher: Karim | room: R102 | not placed
  [3] MAT2101 | teacher: Hasan | room: R103 | not placed
  [4] PHY2101 | teacher: Sultana | room: R104 | not placed
  [5] CSE2106 | teacher: Rahman | room: R105 | not placed


Choose: 6
Course code to place: CSE2103
Day (1=Sun 2=Mon 3=Tue 4=Wed 5=Thu): 1
Slot (1 to 6): 1
Placed CSE2103 on Sun 09:00-10:15.


Choose: 6
Course code to place: CSE2105
Day (1=Sun 2=Mon 3=Tue 4=Wed 5=Thu): 1
Slot (1 to 6): 4
Placed CSE2105 on Sun 13:15-14:30.


Choose: 10

Time         Sun         Mon         Tue         Wed         Thu         
-------------------------------------------------------------------------
09:00-10:15  CSE2103     -           -           -           -           
10:15-11:30  -           -           -           -           -           
11:30-12:45  -           -           -           -           -           
  (30 min break)
13:15-14:30  CSE2105     -           -           -           -           
14:30-15:45  -           -           -           -           -           
15:45-17:00  -           -           -           -           -           


Choose: 11
Idle gaps (empty slots between classes):
  Sun: 2
  Mon: 0
  Tue: 0
  Wed: 0
  Thu: 0
  Whole week: 2


Choose: 6
Course code to place: CSE2106
Day (1=Sun 2=Mon 3=Tue 4=Wed 5=Thu): 1
Slot (1 to 6): 1
Cannot place CSE2106: slot already taken by another class (section clash).


Choose: 9
Teacher or room name that is busy elsewhere: Hasan
Day (1=Sun 2=Mon 3=Tue 4=Wed 5=Thu): 2
Slot (1 to 6): 2
Hasan marked busy.


Choose: 6
Course code to place: MAT2101
Day (1=Sun 2=Mon 3=Tue 4=Wed 5=Thu): 2
Slot (1 to 6): 2
Cannot place MAT2101: teacher Hasan is busy in this slot (teacher clash).


Choose: 12
Undone: Placed CSE2105


Choose: 11
Idle gaps (empty slots between classes):
  Sun: 0
  Mon: 0
  Tue: 0
  Wed: 0
  Thu: 0
  Whole week: 0


Choose: 13
Undo history (newest first):
  Placed CSE2103   <- next undo


Choose: 0
Bye!
```

## Progress

Rule: each member edits only their own section below, after every push.

### Part A: Linked list (list of classes)

Owner: MD Sumon Ali

Status: Done (insert, delete, search, update, traverse working)
Push log:
- 29 Nov: added linked list with insertClass, deleteClass, findById, findByCourse, updateClass, showAllClasses

### Part B: 2D array (weekly routine)

Owner: Md Minhazul Abedin

Status: Done (routine, clashes, gaps and display working)
Push log:
- 30 Nov: added routine array and clash checks
- 30 Nov: added placeClass and removeFromRoutine
- 30 Nov: added idle gap counter and table display

### Part C: Stack (undo) and menu

Owner: Ahmed Farhan Hasan

Status: Done (undo and menu working, tested)
Push log:
- 30 Nov: added array-based stack with push, pop and history
- 01 Dec: added undoLast for add, delete, place, remove and move
- 01 Dec: added menu, input helpers and main
- 02 Dec: fixed some naming conflicts

## Limitations

- One section only. Teacher and room clashes use a busy list that stands in for other sections.
- Course codes, teacher names and room names cannot contain spaces.
- No saving to a file. Data is lost when the program closes.
- Fixed sizes: the undo history holds 100 actions and the busy list holds 50 entries.