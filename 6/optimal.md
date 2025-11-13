# Page Replacement Algorithms (FCFS & Optimal)

A C++ program that simulates and compares two page replacement algorithms: **First-In, First-Out (FCFS)** and the **Optimal (OPT)** algorithm.

## Theory: Page Replacement

In virtual memory systems, **Page Replacement** is a process that occurs when a **page fault** is triggered (a program tries to access a page not in memory) and all available memory frames are already full.

The operating system must choose a "victim" page to evict from a frame to make room for the new page. The goal of a good replacement algorithm is to minimize the total number of page faults.



### 1. First-In, First-Out (FCFS)

This is the simplest page replacement algorithm.

* **Theory:** It evicts the page that has been in memory the **longest** (the "oldest" page).
* **Implementation:** It maintains a simple queue. In this code, a single `index` variable acts as a circular pointer (`(index + 1) % frameSize`). This `index` always points to the frame where the *oldest* page resides, which will be the next victim.

### 2. Optimal (OPT)

This is the "perfect" or "ideal" replacement algorithm. It is impossible to implement in a real-world OS but is used as a benchmark to measure the performance of other algorithms (like LRU).

* **Theory:** It evicts the page that will **not be used for the longest time in the future**. This requires the algorithm to have perfect knowledge of the *entire* future page reference string.
* **Implementation (`findOptimal`):**
    * When a page fault occurs, the `findOptimal` function is called.
    * It looks at all the pages currently in the `frame[]`.
    * For each of these pages, it searches the *future* of the `pages[]` reference string (starting from the current position `curr`) to see when that page will be used next.
    * **Victim Selection:**
        1.  If it finds a page in a frame that is **never used again** in the future, it immediately selects that page as the victim (best choice).
        2.  Otherwise, it selects the page whose next use is **farthest in the future**.

## Algorithm Flow in Code

### `fcfs(pages[], n, frameSize)`

1.  Initializes all `frame[]` slots to `-1` (empty).
2.  `index` is used as a circular queue pointer, initialized to `0`.
3.  Iterates through the `pages[]` reference string.
4.  **Hit Check:** Scans `frame[]`. If the page is found, `found = true`.
5.  **Fault Logic:** If `!found`:
    * A page fault occurs (`faults++`).
    * The page at `frame[index]` is replaced with the new page.
    * The `index` is advanced to the next "oldest" slot: `index = (index + 1) % frameSize`.
6.  Prints the state of the frames after each page access.
7.  Prints the `Total Page Faults`.

### `optimal(pages[], n, frameSize)`

1.  Initializes `frame[]` to `-1` (empty).
2.  Iterates through the `pages[]` reference string.
3.  **Hit Check:** Scans `frame[]`. If the page is found, `found = true`.
4.  **Fault Logic:** If `!found`:
    * A page fault occurs (`faults++`).
    * First, it searches for an empty frame (`-1`).
    * If no empty frame is found (`pos == -1`), it calls `pos = findOptimal(...)` to get the index of the victim page.
    * The new page is placed at `frame[pos]`.
6.  Prints the state of the frames after each page access.
7.  Prints the `Total Page Faults`.

## Compilation & Execution

1.  Save the code as `optimal.cpp`.
2.  Compile with g++:
    ```bash
    g++ optimal.cpp -o paging
    ```
3.  Run the program:
    ```bash
    ./paging
    ```
4.  You will be prompted to enter 17 page requests and then the frame size.