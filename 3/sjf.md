# SJF Scheduling Algorithm (Non-Preemptive)

A C++ implementation of the non-preemptive **Shortest Job First (SJF)** scheduling algorithm. This program simulates the SJF logic for a given set of processes, handling different arrival times.

## Features

* Accepts the **Arrival Time (AT)** and **Burst Time (BT)** for each process.
* Implements a non-preemptive SJF scheduling algorithm.
* Calculates the **Completion Time (CT)**, **Turnaround Time (TAT)**, and **Waiting Time (WT)** for each process.
* Computes the overall **Average Waiting Time**.
* Features a modular design with a separate `sjf()` function for the core logic.

## Key Formulas

* **Turnaround Time (TAT):** `TAT = Completion Time (CT) - Arrival Time (AT)`
* **Waiting Time (WT):** `WT = Turnaround Time (TAT) - Burst Time (BT)`

## Algorithm Flow

1.  Initialize system `time` to 0.
2.  Loop until all processes are marked as complete.
3.  **Selection:** At the current `time`, select the process that:
    * Has already arrived (`AT <= time`).
    * Is not yet completed.
    * Has the minimum **Burst Time (BT)**.
4.  **CPU Idle:** If no process is found (e.g., all have future arrival times), increment `time` by 1 and continue.
5.  **Execution:** Once a process is selected, run it to completion (non-preemptively).
    * Advance `time` by the process's full `BT`.
    * Record its `CT`.
6.  **Calculation:** Compute `TAT` and `WT` for the completed process.
7.  Repeat until all processes are complete.

## Output

The program first displays a detailed table for all processes:
`PID | AT | BT | CT | TAT | WT`

It then prints the final **Average Waiting Time**.

## Compilation & Execution

1.  Save the code as `sjf.cpp`.
2.  Compile with g++:
    ```bash
    g++ sjf.cpp -o sjf
    ```
3.  Run the program:
    ```bash
    ./sjf
    ```