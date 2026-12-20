# ECE151 — Student Records Manager (`TODO.md`)

Track progress for **Project 5: Student Records Manager** (solo build, up to 40 students).

> Grading breakdown: Functionality **40%** | Course concepts **20%** | Input validation **10%** | Code quality **15%** | Demo & discussion **15%** | Bonus **+10%**

---

## 1. Required Features (40%)

- [x] Store student data in parallel arrays (`ids`, `names`, `grades_midterm`, `grades_coursework`, `grades_final`, `count`, `MAX_STUDENTS = 40`)
- [x] Menu-driven `do-while` loop with `switch` in `main()` (add, display all, search, edit, delete, statistics, exit)
- [x] Add a student (`student_add`) with capacity check, duplicate ID rejection, empty name check, and mark range checks
- [x] Calculate student total (`/100`) via function (`total_grades_by_index`)
- [x] Calculate letter grade (`A, B+, B, C+, C, D, F`) via function (`get_letter_grade`)
- [x] Delete a student (`student_remove`) by shifting remaining elements left and decrementing `count`
- [x] Search student by ID (`find_index_by_id`)
- [x] Edit a student's marks (`student_edit_grade_midterm`, `student_edit_grade_coursework`, `student_edit_grade_final`)
- [ ] **Format `display_all()` as an aligned table**
  - [ ] Print table header and handle empty database (`count == 0`)
  - [ ] Include columns: `ID`, `Name`, `Midterm`, `Coursework`, `Final`, `Total`, and `Grade` (`get_letter_grade`)
- [ ] **Improve Search by ID output (menu case 3)**
  - [ ] Display full student record (ID, name, midterm, coursework, final, total, letter grade) instead of only index and total
- [ ] **Implement `display_stats()` and wire up menu case 6**
  - [ ] Handle empty database (`count == 0`)
  - [ ] Class average (`class_avr`)
  - [ ] Highest and lowest totals with the corresponding student names
  - [ ] Number of students who passed (`total >= 60`) and failed (`total < 60`)
  - [ ] Call `print_histogram()` (grade distribution counts + star histogram)
- [ ] **Implement `print_histogram()`**
  - [ ] Count how many students earned each letter grade (`A`, `B+`, `B`, `C+`, `C`, `D`, `F`)
  - [ ] Print counts and a horizontal histogram of `*` characters (using nested loops)
    ```text
    A : ****
    B+: ******
    B : *********
    C : *****
    F : **
    ```
- [ ] **Implement `display_top3()` and wire up menu case 7**
  - [ ] Find the top 3 students **without sorting the arrays** (search for the maximum three times, skipping already-selected indices)
  - [ ] Handle edge cases: `0`, `1`, or `2` students in the database, and tied totals
  - [ ] Print rank, ID, name, total, and letter grade
- [ ] **Fix mismatched commented calls in `main()`**
  - [ ] Case 6: call `db.display_stats()` (not `print_statistics()`)
  - [ ] Case 7: call `db.display_top3()` (not `print_top_three()`)
  - [ ] Case 8: call `db.display_above_avg()` (not `print_above_average()`)

---

## 2. Bonus Features (+10%)

- [ ] **Implement `display_above_avg()` and wire up menu case 8**
  - [ ] Handle empty database (`count == 0`)
  - [ ] Compute class average using `class_avr()`
  - [ ] List all students with `total > class_avg` (ID, name, total, grade)
  - [ ] Print a clear message if no student is strictly above average
- [x] **Generate a report card for one student (`display_student_report`)**
  - [ ] Add missing `return;` inside the `if (index == -1)` guard (see Section 4)
  - [ ] Optionally uncomment/add the above/below/at average comparison line

---

## 3. Input Validation (10%)

- [x] Validate menu choice against non-numeric input (`cin.fail()` recovery)
- [x] Validate mark ranges: midterm (`0–30`), coursework (`0–20`), final (`0–50`)
- [x] Reject duplicate IDs on add and ID edit
- [x] Reject empty student names
- [ ] **Re-prompt on invalid input** in menu actions instead of returning to menu or failing silently:
  - [ ] Case 1 (Add): validate `cin` for ID and marks; re-prompt on invalid/duplicate ID, empty name, or out-of-range marks
  - [ ] Case 3 (Search): validate `cin` for ID
  - [ ] Case 4 (Edit): validate `cin` for ID and marks; re-prompt on invalid marks (and avoid partially updating some marks if another is invalid)
  - [ ] Case 5 (Delete): validate `cin` for ID
  - [ ] Case 9 (Report Card): validate `cin` for ID and **check if database is empty (`count == 0`) before looping** (currently causes an infinite loop when empty)
- [ ] Validate ID format if required (e.g., reject negative or zero IDs)

---

## 4. Known Bugs to Fix in `main.cpp`

- [x] **`display_student_report()`**: Coursework max updated to `MAX_COURSEWORK` (`20.0`)
- [x] **`display_student_report()`**: Final Exam max updated to `MAX_FINAL` (`50.0`)
- [x] **`display_student_report()`**: Pass condition updated to `total >= 60.00`
- [ ] **`display_student_report()`**: `if (index == -1)` prints an error message but is **missing `return;`** (will still access index `-1`)
- [x] **`DEBUG` block in `main()`**: Moved outside the `do-while` loop with 10 seeded test students
- [ ] **`DEBUG` flag**: Set `DEBUG = false` (or remove) before final submission
- [ ] **Minor typos**: `"id doesn't exsits pls try again"` in case 9; comment typo `"silantly"` in `total_grades_by_index`

---

## 5. Code Quality & Course Concepts (35%)

- [x] Add named constants for mark maximums (`MAX_MIDTERM = 30.0`, `MAX_COURSEWORK = 20.0`, `MAX_FINAL = 50.0`)
- [ ] Replace remaining magic numbers with named constants (`PASS_MARK = 60.0`, grade cutoffs, `IGNORE_LIMIT`, error message limits in `check_grades`)
- [ ] Keep `main()` thin: mainly display the menu and call dedicated functions (consider moving case 1/3/4/5/9 input flows into helper functions)
- [ ] Mark read-only `Database` methods `const` (`class_avr`, `get_letter_grade`, `display_all`, `display_student_report`, etc.)
- [ ] Check formatting consistency (`fixed << setprecision(2)` persists globally after `display_student_report()`)
- [ ] Confirm consistent indentation, meaningful variable names, and brief comments on each function
- [ ] Verify clean compile with zero warnings under `-Wall -Wextra -Wpedantic`:
  ```bash
  cmake -B build && cmake --build build
  ```
- [ ] Confirm with instructor/team whether wrapping parallel arrays in `class Database` is fine (project mentions functions + parallel arrays + pointers)

---

## 6. Testing Checklist

- [ ] Empty database behavior for display all, search, edit, delete, stats, top 3, above average, and report card
- [ ] Adding students up to `MAX_STUDENTS = 40` and rejecting the 41st
- [ ] Duplicate ID rejection and out-of-range marks (`< 0`, `> 30` / `> 20` / `> 50`)
- [ ] Non-numeric input at menu prompt and inside each submenu
- [ ] Boundary grades: `0`, `59.99`, `60`, `69.99`, `70`, `74.99`, `75`, `79.99`, `80`, `84.99`, `85`, `89.99`, `90`, `100`
- [ ] Deleting first, middle, and last student (verify element shifting and `count`)
- [ ] Top 3 with `1`, `2`, `3`, and `> 3` students, plus tied totals (verify array order is unchanged)
- [ ] Statistics & histogram match hand-calculated results
- [ ] Report card percentages, max marks (`30`, `20`, `50`), status, and box alignment

---

## 7. Deliverables & Demo Prep

- [ ] Finalize source code (`main.cpp`) with `DEBUG = false` and zero compiler warnings/errors
- [ ] Write short report (2–4 pages):
  - [ ] Project idea and overview
  - [ ] List of all functions with a one-line description of each
  - [ ] Screenshots of sample runs (menu, add + validation error, table, search, edit, delete, stats + histogram, top 3, above average, report card)
- [ ] Prepare all 5 team members for live demo & Q&A:
  - [ ] Parallel arrays and `count` tracking
  - [ ] Input validation & `cin.clear()` / `cin.ignore()`
  - [ ] Element shifting on delete
  - [ ] Top-3 search without sorting
  - [ ] Grade calculation, statistics, and nested-loop star histogram
  - [ ] Bonus features (above average + report card)
