# Dining Philosophers Problem

A C++ program that provides a **deadlock-free** solution to the classic **Dining Philosophers** concurrency problem using `pthreads` and `mutexes`.



## The Theory

The Dining Philosophers problem is a classic metaphor for illustrating synchronization issues in concurrent programming, specifically **deadlock**.

### The Setup

* There are **N** philosophers (e.g., 5) sitting around a circular table.
* Between each philosopher, there is one chopstick. (Total N chopsticks).
* A philosopher's life consists of two alternating states:
    1.  **Thinking:** Requires no resources.
    2.  **Eating:** Requires the philosopher to pick up **both** the chopstick to their left and the chopstick to their right.

### The Problem: Deadlock

A **deadlock** occurs if the system enters a state where no progress can be in. This can easily happen with a naive solution.

Consider this naive algorithm for each philosopher:
1.  Think.
2.  Pick up the **left** chopstick.
3.  Pick up the **right** chopstick.
4.  Eat.
5.  Put down both chopsticks.

**Deadlock Scenario:** What if all 5 philosophers decide to eat at the *exact same time*?
* Philosopher 0 picks up chopstick 0 (left).
* Philosopher 1 picks up chopstick 1 (left).
* Philosopher 2 picks up chopstick 2 (left).
* Philosopher 3 picks up chopstick 3 (left).
* Philosopher 4 picks up chopstick 4 (left).

Now, every philosopher is holding one chopstick and is **waiting** for their right chopstick. But their right chopstick is being held by their neighbor (as their left chopstick). This creates a **circular wait**. No one can eat, and no one will put down their chopstick, leading to a permanent halt.

## The Solution: Resource Hierarchy

This program avoids deadlock by breaking one of the conditions required for it to occur (the circular wait). It does this by implementing a **resource hierarchy** (or **ordered locks**).

Instead of every philosopher picking up "left then right," a global rule is established:

> **Rule:** Every philosopher must lock the chopstick with the **lower index number** first, regardless of whether it is their left or right.

### How it Works

* Each chopstick is a `std::mutex`.
* A philosopher `id` needs chopsticks `id` (left) and `(id + 1) % N` (right).
* **Instead of `lock(left)` then `lock(right)`**, the code does:
    1.  `first = min(left, right)`
    2.  `second = max(left, right)`
    3.  `chopstick[first].lock()`
    4.  `chopstick[second].lock()`

**Example:**
* **Philosopher 0:** Needs (0, 1). `first=0`, `second=1`. Locks 0, then 1.
* **Philosopher 1:** Needs (1, 2). `first=1`, `second=2`. Locks 1, then 2.
* **Philosopher 2:** Needs (2, 3). `first=2`, `second=3`. Locks 2, then 3.
* **Philosopher 3:** Needs (3, 4). `first=3`, `second=4`. Locks 3, then 4.
* **Philosopher 4:** Needs (4, 0). `first=0`, `second=4`. Locks **0**, then **4**.

**Why this prevents deadlock:** The circular wait is broken. Philosopher 4, who caused the deadlock in the naive scenario by holding chopstick 4 while waiting for 0, is now forced to compete with Philosopher 0 for chopstick 0 *first*. Only one of them will get it, and the other must wait. The circular dependency is impossible.

## Algorithm Flow (per Philosopher)

1.  **Think** for a period.
2.  Identify the indices of the left (`id`) and right (`(id + 1) % N`) chopsticks.
3.  Determine the **lower-indexed** chopstick (`first`) and the **higher-indexed** chopstick (`second`).
4.  Acquire the lock for `chopstick[first]`.
5.  Acquire the lock for `chopstick[second]`.
6.  **Eat** for a period.
7.  Release the lock for `chopstick[second]`.
8.  Release the lock for `chopstick[first]`.
9.  Return to step 1 (thinking).

## Compilation & Execution

1.  Save the code as `dining_philosophers.cpp`.
2.  Compile with g++ (C++11 or later), linking the `pthread` library.
    ```bash
    g++ dining_philosophers.cpp -o dp -lpthread -std=c++11
    ```
3.  Run the program:
    ```bash
    ./dp
    ```
4.  Press `Ctrl+C` to stop the infinite loop.