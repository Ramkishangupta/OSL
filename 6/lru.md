# Page Replacement Algorithms (FCFS & LRU)

A C++ program that simulates and compares two classic page replacement algorithms used in operating systems: **First-In, First-Out (FCFS)** and **Least Recently Used (LRU)**.

## Theory: Page Replacement

In a virtual memory system, **Page Replacement** is required when a **page fault** occurs—meaning a program tries to access a page that is not currently in main memory (frames).

If all memory frames are already full, the operating system must decide which page to evict (or "swap out") to make room for the new page. The goal of a good replacement algorithm is to minimize the number of page faults.



### 1. First-In, First-Out (FCFS)

This is the simplest page replacement algorithm.

* **How it works:** It evicts the page that has been in memory the **longest**.
* **Implementation:** It maintains a simple queue of all pages in memory. When a fault occurs, the page at the "head" of the queue (the oldest) is removed, and the new page is added to the "tail."
* **In this code:** A simple `index` variable is used, which cycles from `0` to `frameSize - 1` and wraps around (`(index + 1) % frameSize`). This `index` always points to the frame containing the "oldest" page, which will be the next victim.

### 2. Least Recently Used (LRU)

This algorithm is based on the "principle of locality," which assumes that pages used recently are likely to be used again soon.

* **How it works:** It evicts the page that has not been **accessed or used** for the longest period.
* **Implementation:** It must keep track of *when* each page was last used.
* **In this code:** A `time[]` array stores a "timestamp" for each frame. A global `counter` increments on *every single page access* (both hits and faults).
    * **On a Page Hit:** The `time` for that page's frame is updated to the current `counter` value.
    * **On a Page Fault:**
        1.  If there's an empty frame, it's used.
        2.  If not, the `findLRU()` function is called. This function scans the `time[]` array to find the frame with the **smallest** (oldest) timestamp. This frame is selected as the victim.
        3.  The new page is placed in the victim frame, and its `time` is updated.

## Algorithm Flow in Code

### `fcfs(pages[], n, frameSize)`

1.  Initializes all `frame[]` slots to `-1` (empty).
2.  `index` is used as a circular queue pointer, initialized to `0`.
3.  Iterates through the `pages[]` reference string.
4.  **Hit Check:** Scans `frame[]`. If the page is found, `found = true`.
5.  **Fault Logic:** If `!found`:
    * A page fault occurs (`faults++`).
    * The page at `frame[index]` is replaced with the new page.
    * The `index` is advanced: `index = (index + 1) % frameSize`.
6.  Prints the state of the frames after each page access.
7.  Prints the `Total Page Faults`.

### `lru(pages[], n, frameSize)`

1.  Initializes `frame[]` to `-1` and a `time[]` array.
2.  `counter` is used to timestamp accesses, initialized to `0`.
3.  Iterates through the `pages[]` reference string.
4.  `counter` is incremented on every access (`++counter` is used).
5.  **Hit Check:** Scans `frame[]`. If the page is found:
    * `found = true`.
    * The timestamp is updated: `time[j] = counter`.
6.  **Fault Logic:** If `!found`:
    * A page fault occurs (`faults++`).
    * First, it searches for an empty frame (`-1`).
    * If no empty frame is found (`pos == -1`), it calls `pos = findLRU(time, frameSize)` to get the index of the victim page (the one with the smallest `time` value).
    * The new page is placed at `frame[pos]`.
    * The timestamp for the new page is set: `time[pos] = counter`.
7.  Prints the state of the frames after each page access.
8.  Prints the `Total Page Faults`.

## Compilation & Execution

1.  Save the code as `lru.cpp`.
2.  Compile with g++:
    ```bash
    g++ lru.cpp -o paging
    ```
3.  Run the program:
    ```bash
    ./paging
    ```
4.  You will be prompted to enter 17 page requests and then the frame size.