# Test Cases - Student Attendance Appeal System

CS212 - Data Structures | Section CRN 7205

Build: `g++ -std=c++17 -o appeal MAIN.cpp`

Each test lists the menu input, the expected result, the actual result observed when running the program, and the outcome. Tests T1-T9 have screenshots (Figures 2-10 in `Project_Report.pdf`). Tests T10-T21 were run on the console with the inputs shown.

| # | Category | Input | Expected result | Actual result | Outcome | Evidence |
|---|----------|-------|-----------------|---------------|---------|----------|
| T1 | Normal | `1`; ID `200085561`, name `ahmed amr samir`, course `CS202`, date `19/12/2026`, reason `too lazy to go` | Appeal is added | `Appeal added successfully` | Pass | Report Fig. 2 |
| T2 | Normal | `2`; ID `200085561` | The appeal is shown | `Appeal found`, full record shown | Pass | Report Fig. 3 |
| T3 | Normal | `5` | Pending appeals are listed | The pending appeal is listed | Pass | Report Fig. 4 |
| T4 | Integration | `7`; `A` | Appeal leaves the queue and is approved | Appeal shown, then `Appeal reviewed successfully` | Pass | Report Fig. 5 |
| T5 | Integration | `8` | Decision appears on the stack | `ID 200085561 \| Student: ahmed amr samir \| Status: Approved` | Pass | Report Fig. 6 |
| T6 | Normal | `3`; ID `200085561` | Record is deleted | `Record delete successfully` | Pass | Report Fig. 7 |
| T7 | Empty | `6` (after deleting the only record) | Safe empty message | `List is empty.` | Pass | Report Fig. 8 |
| T8 | Normal | `4` (IDs submitted as 10, 9, 15, 5) | Records sorted by ID | Shown as 5, 9, 10, 15 | Pass | Report Fig. 9 |
| T9 | Normal | `6` (same records) | Records in submission order | Shown as 10, 9, 15, 5 | Pass | Report Fig. 10 |
| T10 | Invalid | Menu: `abc`, then `99` | Error for text; invalid choice for 99 | `Invalid number, try again`, then `Invalid choice` | Pass | Console run |
| T11 | Invalid | `1`; ID: `abc`, then `12x`, then `7` | Number is asked again until valid | `Invalid number, try again` (twice), then the appeal is added | Pass | Console run |
| T12 | Invalid | Submit ID `5` twice | Second one refused | `ID already exists` | Pass | Console run |
| T13 | Invalid | `2`; ID `999` (not present) | Not-found message | `Appeal not found` | Pass | Console run |
| T14 | Invalid | `3`; ID `999` (not present) | Not-found message | `Record not found` | Pass | Console run |
| T15 | Empty | `7` with no pending appeals | Safe message, no crash | `Queue is empty!` then `No appeals to review` | Pass | Console run |
| T16 | Empty | `8` with no decisions | Safe empty message | `Stack is empty` | Pass | Console run |
| T17 | Empty | `4` with no records | Safe empty message | `Tree is empty` | Pass | Console run |
| T18 | FIFO / LIFO | Submit IDs 1, 2, 3; review twice (`A`, `A`); then `8` | Reviewed in order 1, 2; stack shows 2 then 1 | Reviewed 1 then 2; recent decisions: 2, then 1 | Pass | Console run |
| T19 | Normal | Submit ID `7`; `7`; `R`; `8` | Status becomes Rejected | `ID: 7 \| Student: Ali \| Status: Rejected` | Pass | Console run |
| T20 | Integration | Submit ID `1`; review (`A`); delete `1`; `8`; `2` with ID `1` | ID 1 gone from stack and BST | `Stack is empty`; `Appeal not found` | Pass | Console run |
| T21 | Boundary | Submit IDs 30, 10, 20; `4` | Sorted 10, 20, 30 | Shown as 10, 20, 30 | Pass | Console run |
