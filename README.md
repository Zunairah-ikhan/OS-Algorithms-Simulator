# OS Algorithms Simulator

### Introduction

The OS Algorithms Simulator demonstrates how operating systems manage system resources through three main modules: CPU Scheduling, Contiguous Memory Allocation, and Page Replacement. The simulator allows users to provide different datasets at runtime to observe the behavior of different algorithms and compare their performance under varying conditions.

### CPU Scheduling Algorithms

CPU scheduling is the process by which the operating system decides which process gets the CPU next. Since the CPU can run only one process at a time, the OS picks one from the ready queue whenever the CPU becomes free. It aims to maximize CPU utilization and throughput while minimizing the waiting time and response time of processes.

- **First-Come, First-Served (FCFS):** process that comes first and requests the CPU first will be executed first and the next process is only executed when the previous one finishes
- **Shortest-Job-First (SJF):** process from the ready queue that has the smallest execution time executed
- **Shortest-Remaining-Time-First (SRTF):** allows preemption of processes so a running process continues execution until it finishes or a new process with a shorter remaining time arrives
- **Round Robin (RR):** RR assigns time slices, which is defined as a quantum, to each process in equal portions and in circular order

#### Input
- Number of processes.
- Arrival time of each process.
- Burst time of each process.
- Quantum for RR.

#### Output
- Calculation table with waiting time and turnaround time of each process.
- Gantt Chart.
- Average waiting and turnaround time.

### Contiguous Memory Allocation Algorithms

The simulator implements three contiguous memory allocation algorithms:
- **First Fit:** Selects the first suitable memory block.
- **Best Fit:** Selects the smallest suitable memory block.
- **Worst Fit:** Selects the largest suitable memory block.

The implementation uses variable partitioning, allowing the remaining
space of a memory block to be used by subsequent processes.

#### Input
- Number of memory blocks.
- Size of each memory block.
- Number of processes.
- Memory requirement of each process.

#### Output
- Process number and size.
- Allocated block number.
- Available block size before allocation.
- Remaining block size after allocation.

Processes that cannot be allocated are displayed as "Not Allocated".


### Compile and Run
The Contiguous Memory Allocation module is part of the main simulator in `main.cpp`:

```
g++ -o simulator main.cpp
./simulator
```

From the main menu, choose **2. Contiguous Memory Allocation**, then 

**1. First Fit**

**2. Best Fit**

**3. Worst Fit**.

### Sample Results

The same sample input is used for all three contiguous memory allocation algorithms.

**Menu choices:**
- First Fit: `2`, then `1`.
- Best Fit: `2`, then `2`.
- Worst Fit: `2`, then `3`.

**Sample input:**
```
Enter the number of memory blocks: 5
Enter the size of each block: 300 150 450 250 100
Enter the number of processes: 5
Enter the size of each process: 120 240 180 400 100
```

**Sample output:**

```
--- First Fit ---

Process No.    Process Size    Block no.        Size Before    Remaining Size
1              120             1                300            180
2              240             3                450            210
3              180             1                180            0
4              400             Not Allocated    -              -
5              100             2                150            50
```

```
--- Best Fit ---

Process No.    Process Size    Block no.        Size Before    Remaining Size
1              120             2                150            30
2              240             4                250            10
3              180             1                300            120
4              400             3                450            50
5              100             5                100            0
```

```
--- Worst Fit ---

Process No.    Process Size    Block no.        Size Before    Remaining Size
1              120             3                450            330
2              240             3                330            90
3              180             1                300            120
4              400             Not Allocated    -              -
5              100             4                250            150
```

### Page Replacement Algorithms

It compares three page replacement algorithms: **FIFO**, **Optimal**, and **LRU**. Given a frame size and a reference string, it reports the number of page faults, hits, hit ratio, and miss ratio for each algorithm in a single summary table.


#### Compile and Run

The page replacement module is part of the main simulator in `main.cpp`:

```
g++ -o simulator main.cpp
./simulator
```

From the main menu, choose **3. Page Replacement Algorithms**, then **1. Run FIFO, Optimal and LRU and compare**.

#### Input

The program prompts for:

1. Frame size
2. Number of references
3. The reference string (page numbers separated by spaces)

#### Metrics

- Hits = total references - page faults
- Hit ratio = hits / total references
- Miss ratio = page faults / total references
  
#### Sample Run

Menu choices: `3`, then `1`.

Input:

```
Enter frame size: 3
Enter number of references: 20
Enter reference string: 7 0 1 2 0 3 0 4 2 3 0 3 2 1 2 0 1 7 0 1
```

Output:

```
Algorithm Page Faults   Hits        Hit Ratio   Miss Ratio
------------------------------------------------------------
FIFO      15            5           0.25        0.75
Optimal   9             11          0.55        0.45
LRU       12            8           0.40        0.60
```

### References

1. [GeeksforGeeks/FCFS](https://www.geeksforgeeks.org/operating-systems/program-for-fcfs-cpu-scheduling-set-1/) : used to understand running of the FCFS Algorithm

2. [GeeksforGeeks/First Fit](https://www.geeksforgeeks.org/dsa/program-first-fit-algorithm-memory-management/) : used as a reference for implementing the First Fit algorithm.

3. [GeeksforGeeks/Best Fit](https://www.geeksforgeeks.org/dsa/program-best-fit-algorithm-memory-management/) : used as a reference for implementing the Best Fit algorithm.

4. [GeeksforGeeks/Worst Fit](https://www.geeksforgeeks.org/dsa/program-worst-fit-algorithm-memory-management/) : used as a reference for implementing the Worst Fit algorithm.

5. [GeeksforGeeks/Pass by Reference](https://www.geeksforgeeks.org/cpp/cpp-functions-pass-by-reference/) : used to understand parameter passing by reference.

6. [GeeksforGeeks/Const Reference](https://www.geeksforgeeks.org/cpp/const-reference-vs-normal-parameter-passing-in-cpp/) : used to understand parameter passing by const reference.

7. Silberschatz, A., Galvin, P. B., & Gagne, G. (2018). Operating system concepts (10th ed.). John Wiley & Sons.
