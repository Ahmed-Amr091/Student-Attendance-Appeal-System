# Student Attendance Appeal System

CS212 - Data Structures | Misr University for Science and Technology (MUST) | Fall 2026-2027

A menu-driven C++ console application that manages student attendance appeals. Students submit appeals, which wait in a queue until they are reviewed. Each reviewed appeal is approved or rejected, then stored and indexed so it can be found again quickly.

All four data structures are implemented manually, with no `std::stack`, `std::queue`, `std::list`, or `std::map`.

## Data structures and their roles

| Structure | Class (file) | Role in the system |
|-----------|--------------|--------------------|
| **Queue** (FIFO) | `AppealQueue` (`queue.h`) | Appeals awaiting review. The oldest appeal is reviewed first. |
| **Stack** (LIFO) | `Stack` (`Stack.h`) | Recent decisions. The newest decision is shown first. |
| **Linked list** | `AppealList` (`LinkedList.hpp`) | Main store of all appeal records, in submission order. |
| **Binary search tree** | `BST` (`BST.h`) | Index by appeal ID for fast lookup and sorted display. |

`Appeal.hpp` defines the shared `Appeal` record (ID, student name, course, date, reason, status).

## Menu

| Option | Action |
|--------|--------|
| 1 | Submit a new appeal |
| 2 | Search an appeal by ID |
| 3 | Delete a record |
| 4 | Show all records sorted by ID |
| 5 | Show pending appeals |
| 6 | Show all records |
| 7 | Review the next appeal (Approve or Reject) |
| 8 | Show recent decisions |
| 0 | Exit |

## Workflow

1. **Submit (1):** the appeal is checked for a duplicate ID, given the status `Pending`, then added to the BST, the linked list, and the queue.
2. **Review (7):** the oldest appeal leaves the queue. The reviewer approves or rejects it, the status is updated, and the decision is pushed onto the stack.
3. **Search (2):** the BST finds an appeal by ID without scanning every record.
4. **Delete (3):** the record is removed from the BST, the linked list, and the stack so the structures stay consistent.

## Project structure

```
Student-Attendance-Appeal-System/
    README.md
    Source_Code/
        MAIN.cpp
        Appeal.hpp
        Stack.h
        queue.h
        LinkedList.hpp
        BST.h
    Screenshots/
```
## Complexity

| Operation | Structure | Time |
|-----------|-----------|------|
| enqueue, dequeue | Queue | O(1) |
| push, pop | Stack | O(1) |
| removeByID | Stack | O(n) |
| Insert (includes duplicate check), Search, Remove | Linked list | O(n) |
| Insert, Search, Remove | BST | O(log n) average, O(n) worst case |
| Inorder traversal | BST | O(n) |
| Bubble sort (`AppealList::SortByID`, `AppealQueue::sortByDate`) | List, Queue | O(n^2) |

The BST finds an appeal by ID in O(log n) on average, while the linked list needs O(n). That is why the system keeps both.

## Input validation

- Numbers (menu choice, IDs) are read as full lines, so letters and mixed input like `12abc` are rejected and re-requested.
- Duplicate IDs are refused at submission.
- Reviewing an empty queue, or searching or deleting a missing ID, prints a clear message.
- Invalid menu choices are reported and the menu is shown again.

## Team

| Member | University ID | Role |
|--------|---------------|------|
| Jana ahmed mohamed | 200070044 | Stack |
| mayar nabil sayd | 200081738 | Queue and sorting |
| ahmed ashraf ghallab | 200080340 | Linked list |
| ahmed amr samir | 200085561 | Appeal record, BST |
| Mohamed wael mohamed | 200071306| main menu, testing |

Section CRN: 7205
