# Eyewear Repair Service Center

**Course:** Data Structures\
**Language:** C++ (C++11 compatible)\
**Main source file:** `main.cpp`

## Project overview

Eyewear Repair Service Center is a menu-driven C++ console application
for managing eyewear repair tickets and their workflow. It demonstrates
four manually implemented data structures and connects them through a
practical repair process.

## Data structures

-   **Binary Search Tree (BST):** stores repair tickets using ticket ID
    as the key. Supports insertion, searching, inorder display, and
    deletion.
-   **Queue:** a fixed-size array queue stores waiting ticket IDs and
    processes them in FIFO order.
-   **Stack:** a fixed-size array stack stores completed ticket IDs and
    displays the most recently completed repair first (LIFO).
-   **Singly Linked List:** stores component records with component ID,
    related ticket ID, component name, quantity, and a next pointer.

## Features

1.  Register a repair with an automatically assigned ticket ID.
2.  Select a repair problem from a numbered list: Broken Frame, Broken
    Lens, Loose Screw, Missing Nose Pad, Bent Frame, Broken Temple /
    Arm, or Other.
3.  Enter a custom description when Other is selected.
4.  Display all repair tickets and search by ticket ID.
5.  Display waiting repairs and start the next repair.
6.  Add components to the currently active repair.
7.  Display, search, delete, traverse, and sort component records.
8.  Sort component records by quantity in ascending order.
9.  Complete the active repair and view recent completions.
10. Update ticket details, including selecting a repair problem from the
    same numbered list.
11. Delete a ticket only while its status is Waiting; the ticket is also
    removed from the waiting queue and any linked component records.

## Compile and run

Using g++:

``` bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o eyewear_repair
./eyewear_repair
```

On Windows with MinGW:

``` bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o eyewear_repair.exe
eyewear_repair.exe
```

In Visual Studio, place the complete source code in `main.cpp`, build
the solution, and run the console application.

## Typical workflow

1.  Register repair tickets and choose a problem from the menu.
2.  Search or display tickets to verify their information.
3.  Start the next waiting repair.
4.  Add components to the active repair.
5.  Complete the repair.
6.  View recent completions to observe LIFO order.
7.  Search, delete, display, or sort component records.
8.  Update or delete a waiting ticket when required.

## Complexity summary

Let `n` be the number of tickets, `q` the number of waiting tickets, `c`
the number of component records, and `s` the number of completed
repairs.

  Operation                                             Time complexity
  -------------------------------------- ------------------------------
  BST search / insert / delete             Average O(log n), worst O(n)
  BST inorder display                                              O(n)
  Queue enqueue / dequeue                                          O(1)
  Queue display / ticket removal                                   O(q)
  Stack push / pop                                                 O(1)
  Stack display                                                    O(s)
  Linked-list append / search / delete                             O(c)
  Linked-list display / traversal                                  O(c)
  Component sorting by quantity                                   O(c²)

## Limitations

-   Data is stored in memory only and is lost when the application
    exits.
-   The Queue is a fixed-size linear array queue, not a circular queue.
-   The BST is not self-balancing and may become skewed.
-   Only one repair can be in progress at a time.
-   Input validation is basic; numeric repair-problem selection handles
    non-numeric and out-of-range choices, but not every field has full
    validation.
-   Component sorting uses a simple nested-loop comparison method.

## Testing

Manual testing was reported as successful by the project developer. The
accompanying test-case document lists the functional scenarios and edge
cases. Repeat the tests after any future source-code changes.

## Project files

-   `main.cpp` --- final C++ source code.
-   `README.md` --- project overview and run instructions.
-   `Test_Cases.docx` --- test scenarios and results.
-   `Eyewear_Repair_Service_Center_Report.docx` --- editable report.
-   `Eyewear_Repair_Service_Center_Report.pdf` --- PDF report.

## Student information

-   Student name: \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_
-   Student ID: \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_
-   Course / section: \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_
