# OS Algorithms Simulator

### CPU Scheduling Algorithms

### Contiguous Memory Allocation Algorithms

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

#### Metrics

- Hits = total references - page faults
- Hit ratio = hits / total references
- Miss ratio = page faults / total references

### Installation & Configuration

### Sample Outputs

### References

1. [GeeksforGeeks/FCFS](https://www.geeksforgeeks.org/operating-systems/program-for-fcfs-cpu-scheduling-set-1/) : used to understand running of the FCFS Algorithm
2. 
