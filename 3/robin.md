# Round Robin Scheduling Algorithm

A C++ implementation of the **Round Robin (RR)** scheduling algorithm. This program simulates preemptive scheduling based on a fixed **Time Quantum (TQ)** and handles processes with different arrival times.

## Features

* Accepts **Arrival Time (AT)** and **Burst Time (BT)** for each process.
* Accepts a **Time Quantum (TQ)** value from the user.
* Implements the **preemptive** Round Robin logic.
* Calculates **Completion Time (CT)**, **Turnaround Time (TAT)**, and **Waiting Time (WT)** for each process.
* Computes the overall **Average Waiting Time**.
* Uses a `remBT[]` array to track the remaining burst time for each process.

## Key Formulas

* **Turnaround Time (TAT):** `TAT = Completion Time (CT) - Arrival Time (AT)`
* **Waiting Time (WT):** `WT = Turnaround Time (TAT) - Burst Time (BT)`

## Algorithm Flow

1.  Initialize system `time` to 0. A `remBT[]` array is created as a copy of the original burst times (`bt[]`).
2.  Loop until all processes are marked as complete.
3.  Inside the loop, iterate through all processes (from P0 to Pn-1) to simulate the ready queue.
4.  **Process Check:** For each process `i`, check if:
    * It has already arrived (`AT[i] <= time`).
    * It still has remaining burst time (`remBT[i] > 0`).
5.  **Execution:** If a process is eligible, it runs for one of two durations:
    * **If `remBT[i] > TQ`:** The process runs for the full time quantum. `time` is advanced by `TQ`, and `remBT[i]` is reduced by `TQ`.
    * **If `remBT[i] <= TQ`:** The process runs for its remaining time (it finishes). `time` is advanced by `remBT[i]`, and `remBT[i]` is set to 0.
6.  **Completion:** When a process finishes (`remBT[i]` becomes 0), its `CT`, `TAT`, and `WT` are calculated and it's marked as complete.
7.  **CPU Idle:** If the loop iterates through all processes and finds no eligible one (e.g., all remaining processes have future arrival times), `time` is incremented by 1 to prevent a deadlock.
8.  Repeat until all processes are complete.

## Output

The program first displays a detailed table for all processes:
`PID | AT | BT | CT | TAT | WT`

It then prints the final **Average Waiting Time**.

## Compilation & Execution

1.  Save the code as `round_robin.cpp`.
2.  Compile with g++:
    ```bash
    g++ round_robin.cpp -o rr
    ```
3.  Run the program:
    ```bash
    ./rr
    ```