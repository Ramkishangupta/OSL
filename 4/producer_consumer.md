# Producer-Consumer Problem (C++ & POSIX Semaphores)

This is a C++ implementation of the classic **Producer-Consumer** (or Bounded Buffer) problem. It uses C++ `std::thread` and `std::mutex` for threading and basic locking, combined with POSIX `sem_t` semaphores for managing the buffer slots.

## The Theory

The Producer-Consumer problem is a classic synchronization challenge.

* **Producer:** A thread that generates data ("items") and places them into a shared buffer.
* **Consumer:** A thread that removes items from the shared buffer and consumes them.
* **Buffer:** A shared, fixed-size queue used for communication between the producer and consumer.



### The Synchronization Challenges

There are three main challenges to solve:

1.  **Buffer Overflow:** The producer must not try to add an item if the buffer is already full. It must **wait** until a slot becomes available.
2.  **Buffer Underflow:** The consumer must not try to remove an item if the buffer is empty. It must **wait** until an item is produced.
3.  **Race Condition (Mutual Exclusion):** The producer and consumer must not access the buffer at the *exact same time*. The code that modifies the buffer (adding/removing items and updating indices) is a **"critical section"** and must be protected.

## Solution using Semaphores & Mutex

This code uses three synchronization primitives to solve these challenges:

1.  `sem_t empty_slots` **(The "Empty Slots" Counter)**
    * This is a POSIX counting semaphore initialized to `BUFFER_SIZE` (e.g., 5).
    * It represents the number of **empty slots** available.
    * The **Producer** calls `sem_wait(&empty_slots)` *before* producing. If this is 0 (buffer is full), the producer blocks (sleeps).
    * The **Consumer** calls `sem_post(&empty_slots)` *after* consuming, signaling that one more slot is now empty.

2.  `sem_t full_slots` **(The "Filled Slots" Counter)**
    * This is a POSIX counting semaphore initialized to `0`.
    * It represents the number of **filled slots** (items available).
    * The **Consumer** calls `sem_wait(&full_slots)` *before* consuming. If this is 0 (buffer is empty), the consumer blocks.
    * The **Producer** calls `sem_post(&full_slots)` *after* producing, signaling that one more item is now available.

3.  `std::mutex mtx` **(The "Buffer Lock")**
    * This is a C++ mutex (a lock) used to ensure **mutual exclusion**.
    * It protects the critical section (the code that directly accesses the `buffer[]` array and the `in_`/`out_` indices).
    * Both the producer and consumer must **lock the mutex** (`mtx.lock()`) before accessing the buffer and **unlock it** (`mtx.unlock()`) immediately after.

## Algorithm Flow

### Producer Thread

1.  **Loop forever:**
2.  `sem_wait(&empty_slots)`: Wait for an empty slot. If 0, block.
3.  `mtx.lock()`: Lock the buffer.
4.  ***Critical Section:*** Place the new item in `buffer[in_]`.
5.  `mtx.unlock()`: Unlock the buffer.
6.  `sem_post(&full_slots)`: Signal to the consumer that an item is now available.
7.  `sleep(1)`: (To make the output easier to read).

### Consumer Thread

1.  **Loop forever:**
2.  `sem_wait(&full_slots)`: Wait for an item. If 0, block.
3.  `mtx.lock()`: Lock the buffer.
4.  ***Critical Section:*** Read the item from `buffer[out_]`.
5.  `mtx.unlock()`: Unlock the buffer.
6.  `sem_post(&empty_slots)`: Signal to the producer that a slot is now free.
7.  `sleep(1)`: (To make the output easier to read).

## Output

The program will run indefinitely, with the producer and consumer taking turns. The `sleep(1)` in each thread ensures they run at a similar pace, clearly showing the "produced" and "consumed" messages.