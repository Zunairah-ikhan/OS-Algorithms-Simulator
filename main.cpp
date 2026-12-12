#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <string>
#include <queue>
#include <iomanip>
#include <limits>
using namespace std;

// 1. CPU SCHEDULING ALGORITHMS
struct Process
{
    int id;  // unique process identifier i.e. PID
    int at;  // arrival time
    int bt;  // burst time
    int rt;  // remaining time, for Preemptive SJF
    int ct;  // completion time
    int wt;  // waiting time
    int tat; // turnaround time
};
struct GanttBlock{
    string name;
    int start;
    int end;
};
int read()
{
    string s;
    getline(cin, s);
    if (s.empty())
        return 0;
    stringstream ss(s);
    int val;
    if (ss >> val)
        return val;
    return 0;
}
void addGanttBlock(vector<GanttBlock> &chart, const string &name, int startTime, int endTime)
{
    if (startTime >= endTime)
        return;
    if (!chart.empty() && chart.back().name == name && chart.back().end == startTime)
    {
        chart.back().end = endTime;
    }
    else
    {
        chart.push_back({name, startTime, endTime});
    }
}
void print(const string &algo, const vector<Process> &process, const vector<GanttBlock> &chart)
{
    cout << endl << algo << " Algorithm" << endl;
    cout << endl << "Gantt Chart" << endl;
    for (const auto &block : chart)
    {
        cout << "|" << block.name << " (" << block.start << "-" << block.end << ") ";
    }
    cout << "|" << endl;
    cout << endl << "Calculations Table: " << endl;
    cout << "______________________________________________________________________________" << endl;
    cout << "Process\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time" << endl;
    cout << "______________________________________________________________________________" << endl;
    double sum_wt = 0.0;
    double sum_tat = 0.0;
    for (const auto &p : process)
    {
        sum_wt += p.wt;
        sum_tat += p.tat;
        cout << "P" << p.id << "\t" << p.at << "\t\t" << p.bt << "\t\t" << p.wt << "\t\t" << p.tat << "\n";
    }
    int n = static_cast<int>(process.size());
    cout << endl << "Average Waiting Time: " << sum_wt / n;
    cout << endl << "Average Turnaround Time: " << sum_tat / n << endl<<endl;
}

// 1.1 FCFS
void fcfs(vector<Process> p){
    int n = static_cast<int>(p.size());
    vector<GanttBlock> chart;
    sort(p.begin(), p.end(), [](const Process& a, const Process& b){
        if (a.at != b.at) return a.at < b.at;
        return a.id < b.id;
    });
    int time = 0;
    for (int i = 0; i<n; i++){
        if (time < p[i].at){
            addGanttBlock(chart, "idle", time, p[i].at);
            time = p[i].at;
        }
        int start = time;
        time+=p[i].bt;
        p[i].ct = time;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
        addGanttBlock(chart, "P"+to_string(p[i].id), start, time);
    }
    sort(p.begin(), p.end(), [](const Process& a, const Process& b){
        return a.id < b.id;
    });
    print("FCFS ", p, chart);
}

// 1.2 Non-Preemptive SJF
void sjf(vector<Process> p){
    int n = static_cast<int>(p.size());
    vector<bool> done(n, false);
    vector<GanttBlock> chart;
    int completed = 0;
    int time = 0;
    while(completed < n){
        int index = -1;
        for(int i=0;i<n;i++){
            if(!done[i] && p[i].at<=time){
                if(index==-1 ||
                p[i].bt<p[index].bt ||
                (p[i].bt==p[index].bt && p[i].at<p[index].at) ||
                (p[i].bt==p[index].bt && p[i].at==p[index].at && p[i].id<p[index].id)
            ){ index = i; }
            }
        }
        if (index==-1){
            int next = numeric_limits<int>::max();
            for(int i=0;i<n;i++){
                if(!done[i] && p[i].at<next){ next = p[i].at; }
            }
            addGanttBlock(chart, "idle", time, next);
            time = next;
        } else {
            int start = time;
            time += p[index].bt;
            p[index].ct=time;
            p[index].tat=p[index].ct - p[index].at;
            p[index].wt=p[index].tat-p[index].bt;
            done[index]=true;
            completed++;
            addGanttBlock(chart,"P"+to_string(p[index].id),start,time);
        }
    }
    print("SJF(Non Preemptive)", p, chart);
}

// 1.3 Preemptive SJF or SRTF
void srtf(vector<Process> p){
    int n = static_cast<int>(p.size());
    vector<GanttBlock> chart;
    int completed = 0;
    int time = 0;
    while(completed < n){
        int index = -1;
        for(int i=0;i<n;i++){
            if(p[i].rt>0 && p[i].at<=time){
                if(index==-1 ||
                p[i].rt<p[index].rt ||
                (p[i].rt==p[index].rt && p[i].at<p[index].at) ||
                (p[i].rt==p[index].rt && p[i].at==p[index].at && p[i].id<p[index].id)
            ){ index = i; }
            }
        }
        if (index==-1){
            addGanttBlock(chart, "idle", time, time+1);
            time++;
        } else {
            addGanttBlock(chart, "P"+to_string(p[index].id), time, time+1);
            p[index].rt--;
            time++;

            if (p[index].rt == 0){
                p[index].ct=time;
                p[index].tat=p[index].ct - p[index].at;
                p[index].wt=p[index].tat-p[index].bt;
                completed++;
            }
        }
    }
    print("SRTF", p, chart);
}

// 1.4 RR
void rr(vector<Process> p, int quantum) {
    int n = static_cast<int>(p.size());
    vector<bool> inQueue(n, false);
    queue<int> readyQueue;
    vector<GanttBlock> chart;
    int completed = 0;
    int time = 0;
    auto enqueueArrivals = [&](int t) {
        vector<int> candidates;
        for (int i = 0; i < n; i++) {
            if (!inQueue[i] && p[i].rt > 0 && p[i].at <= t) {
                candidates.push_back(i);
            }
        }
        sort(candidates.begin(), candidates.end(), [&](int a, int b) {
            if (p[a].at != p[b].at) return p[a].at < p[b].at;
            return p[a].id < p[b].id;
        });
        for (int idx : candidates) {
            readyQueue.push(idx);
            inQueue[idx] = true;
        }
    };
    enqueueArrivals(0);
    while (completed < n) {
        if (readyQueue.empty()) {
            int next = numeric_limits<int>::max();
            for (int i = 0; i < n; i++) {
                if (p[i].rt > 0 && p[i].at < next) {
                    next = p[i].at;
                }
            }
            if (time < next) {
                addGanttBlock(chart, "IDLE", time, next);
                time = next;
            }
            enqueueArrivals(time);
            continue;
        }
        int index = readyQueue.front();
        readyQueue.pop();
        int runTime = min(quantum, p[index].rt);
        int startTime = time;
        time += runTime;
        p[index].rt -= runTime;
        addGanttBlock(chart, "P"+to_string(p[index].id), startTime, time);
        enqueueArrivals(time);
        if (p[index].rt == 0) {
            p[index].ct = time;
            p[index].tat = p[index].ct - p[index].at;
            p[index].wt = p[index].tat - p[index].bt;
            completed++;
        } else { readyQueue.push(index); }
    }
    print("RR (Quantum = " + to_string(quantum) + ")", p, chart);
}

// 2. CONTIGUOUS MEMORY ALLOCATION ALGORITHMS
// get user input for memory blocks and processes
void get_input(int &m, int &n, vector<int> &blockSize, vector<int> &processSize) {
    cout << "Enter the number of memory blocks: ";
    cin >> m;
    blockSize.resize(m);
    cout << "Enter the size of each block: ";
    for (int i = 0; i < m; i++) {
        cin >> blockSize[i];
    }
    cout << "Enter the number of processes: ";
    cin >> n;
    // Resize vector to store the sizes of the processes
    processSize.resize(n);
    cout << "Enter the size of each process: ";
    for (int i = 0; i < n; i++) {
        cin >> processSize[i];
    }
}

// display the allocation status of each process
void display_allocation_status(int n, const vector<int> &processSize,
    const vector<int> &allocation,
    const vector<int> &beforeAllocation,
    const vector<int> &afterAllocation) {
    cout << "\nProcess No.\tProcess Size\tBlock no.\tSize Before\tRemaining Size\n";
    // loop through each process and print the details of its allocation status
    for (int i = 0; i < n; i++)
    {
        cout << " " << i+1 << "\t\t" << processSize[i] << "\t\t";
        // Print the process number and size
        if (allocation[i] != -1)
            cout << allocation[i] + 1 << "\t\t" << beforeAllocation[i] << "\t\t" << afterAllocation[i];
            // If allocated, print the block number and its size before and after allocation
        else
        // if the process is not allocated a block, print "Not Allocated"
            cout << "Not Allocated\t -\t\t -";
        cout << endl;
    }
}
    
void first_fit() {
    cout << "========= First Fit Memory Allocation Algorithm selected =========" << endl;
    int m, n; //m is the number of memory blocks, n is the number of processes
    vector<int> blockSize;
    vector<int> processSize;
    get_input(m, n, blockSize, processSize);

    // Store the available size of the selected block before allocation
    vector<int> beforeAllocation(n, 0);
    // Store the remaining size of the selected block after allocation
    vector<int> afterAllocation(n, 0);
    // Initialize each process's allocation status to -1 (not allocated)
    vector<int> allocation(n, -1);

    // loop through each process in their given order
    for (int i = 0; i < n; i++)
    {
        int candidateIdx = -1; // Initialize the first fit block index to -1
        for (int j = 0; j < m; j++)
        // loop through each block to find the first suitable block for the current process
        {
            if (blockSize[j] >= processSize[i]) 
            {   candidateIdx = j; 
                break; 
                // stop searching once the first suitable block is found 
            }
        }
                if(candidateIdx != -1) // If we found a block for the current process
                {
                    // Store the available size of block j before allocation
                    beforeAllocation[i] = blockSize[candidateIdx];
                    // Allocate block j to the current process
                    allocation[i] = candidateIdx;
                    // reduce the available memory in this block
                    blockSize[candidateIdx] -= processSize[i];
                   // update the remaining size of the block after allocation
                    afterAllocation[i] = blockSize[candidateIdx];   
                }
    }
    cout<<"--- First Fit ---"<<endl;
    display_allocation_status(n, processSize, allocation, beforeAllocation, afterAllocation); 
    // Call the function to display the allocation status of each process
}

void best_fit() {
    cout << "========= Best Fit Memory Allocation Algorithm selected =========" << endl;
    int m, n; //m is the number of memory blocks, n is the number of processes
    vector<int> blockSize;
    vector<int> processSize;
    get_input(m, n, blockSize, processSize); 

    vector<int> beforeAllocation(n, 0);
    vector<int> afterAllocation(n, 0);
    vector<int> allocation(n, -1);

    //loop through each process in its given order 
    for (int i = 0; i < n; i++) 
    {
        int candidateIdx = -1; 
        // Initialize the best fit block index to -1
        for (int j = 0; j < m; j++) 
        // Search for the smallest suitable memory block
        {   if (blockSize[j] == processSize[i])
            {   candidateIdx = j; 
                // If the block size is equal to the process size, we found the best fit block
                break; 
                // Break the loop since we found the best fit block
            } 
            else if (blockSize[j] >= processSize[i]) 
            {// Check if the block has enough available memory for the current process
                if (candidateIdx == -1)
                // If no suitable block has been found yet
                    candidateIdx = j; // Set block j as the initial best fit candidate
                else if (blockSize[candidateIdx] > blockSize[j])  
                // If the current block is smaller than the previous candidate
                    candidateIdx = j;  
                    // Update the best fit candidate to the smaller blockk
            }
        }

        // If we found a block that is best fit for the current process 
        if (candidateIdx != -1) 
        {   // store the size of the block before allocation    
            beforeAllocation[i] = blockSize[candidateIdx]; 
            // we allocate the best fit block to the current process
            allocation[i] = candidateIdx; 
            // Reduce available memory in this block. 
            blockSize[candidateIdx] -= processSize[i]; 
            // update the remaining size of the block after allocation
            afterAllocation[i] = blockSize[candidateIdx];         
        } 
    } 
    cout<<"--- Best Fit ---"<<endl;
    display_allocation_status(n, processSize, allocation, beforeAllocation, afterAllocation); // Call the function to display the allocation status of each process

} 

void worst_fit() {
    cout << "========= Worst Fit Memory Allocation Algorithm selected =========" << endl;
    int m, n; //m is the number of memory blocks, n is the number of processes
    vector<int> blockSize;
    vector<int> processSize;
    get_input(m, n, blockSize, processSize); // Call the function to get user input for memory blocks and processes
    
    // Store the available size of the selected block before allocation
    vector<int> beforeAllocation(n, 0);
    // Store the remaining size of the selected block after allocation
    vector<int> afterAllocation(n, 0);
    // Initialize each process's allocation status to -1 (not allocated)
    vector<int> allocation(n, -1);



    // loop through each process in their given order
    for (int i=0; i<n; i++)
    {
        int candidateIdx = -1;
        // Initialize the worst fit block index to -1
        for (int j=0; j<m; j++)
        {// Search for the largest suitable memory block
            if (blockSize[j] >= processSize[i]) // If block j is suitable for process i
            {
                if (candidateIdx == -1) // If no worst fit block has been found yet
                    candidateIdx = j; // Set block j as the initial worst fit candidate
                else if (blockSize[candidateIdx] < blockSize[j]) // If block j is larger than the worst fit block found so far
                    candidateIdx = j; // Update the worst fit candidate to the larger block
            }
        }

        // If we found a block for current process
        if (candidateIdx != -1)
        {
           // store the size of the block before allocation
            beforeAllocation[i] = blockSize[candidateIdx];
            // allocate the worst fit block to the current process
            allocation[i] = candidateIdx;
            // Reduce available memory in this block.
            blockSize[candidateIdx] -= processSize[i];
            // update the remaining size of the block after allocation
            afterAllocation[i] = blockSize[candidateIdx]; 
        }
    }
    cout<<"--- Worst Fit ---"<<endl;
  display_allocation_status(n, processSize, allocation, beforeAllocation, afterAllocation); 
  // Call the function to display the allocation status of each process

}

// 3. PAGE REPLACEMENT ALGORITHMS
int pageFifo(int frames, const vector<int> &refs)
{
    vector<int> mem;
    int oldest = 0, faults = 0;
    for (int p : refs)
    {
        if (find(mem.begin(), mem.end(), p) != mem.end())
            continue; // hit
        faults++;
        if ((int)mem.size() < frames)
        {
            mem.push_back(p);
        }
        else
        {
            mem[oldest] = p;
            oldest = (oldest + 1) % frames;
        }
    }
    return faults;
}

int pageLru(int frames, const vector<int> &refs)
{
    vector<int> mem, lastUsed;
    int faults = 0;
    for (int i = 0; i < (int)refs.size(); i++)
    {
        int p = refs[i];
        auto it = find(mem.begin(), mem.end(), p);
        if (it != mem.end())
        {
            lastUsed[it - mem.begin()] = i;
            continue;
        }
        faults++;
        if ((int)mem.size() < frames)
        {
            mem.push_back(p);
            lastUsed.push_back(i);
        }
        else
        {
            int victim = min_element(lastUsed.begin(), lastUsed.end()) - lastUsed.begin();
            mem[victim] = p;
            lastUsed[victim] = i;
        }
    }
    return faults;
}

int pageOptimal(int frames, const vector<int> &refs)
{
    vector<int> mem;
    int faults = 0, n = refs.size();
    for (int i = 0; i < n; i++)
    {
        int p = refs[i];
        if (find(mem.begin(), mem.end(), p) != mem.end())
            continue;
        faults++;
        if ((int)mem.size() < frames)
        {
            mem.push_back(p);
        }
        else
        {
            int victim = 0, farthest = -1;
            for (int j = 0; j < (int)mem.size(); j++)
            {
                int next = n; // n = never used again
                for (int k = i + 1; k < n; k++)
                {
                    if (refs[k] == mem[j])
                    {
                        next = k;
                        break;
                    }
                }
                if (next > farthest)
                {
                    farthest = next;
                    victim = j;
                }
            }
            mem[victim] = p;
        }
    }
    return faults;
}

void runPageReplacement()
{
    int frames, n;
    cout << "Enter frame size: ";
    cin >> frames;
    cout << "Enter number of references: ";
    cin >> n;

    if (frames <= 0 || n <= 0)
    {
        cout << "Frame size and number of references must be positive." << endl;
        return;
    }

    vector<int> refs(n);
    cout << "Enter reference string: ";
    for (int i = 0; i < n; i++)
        cin >> refs[i];

    string names[3] = {"FIFO", "Optimal", "LRU"};
    int faults[3] = {pageFifo(frames, refs), pageOptimal(frames, refs), pageLru(frames, refs)};

    cout << endl
         << left << setw(10) << "Algorithm"
         << setw(14) << "Page Faults"
         << setw(12) << "Hits"
         << setw(12) << "Hit Ratio"
         << setw(12) << "Miss Ratio" << endl;
    cout << string(60, '-') << endl;

    cout << fixed << setprecision(2);
    for (int i = 0; i < 3; i++)
    {
        int hits = n - faults[i];
        double hitRatio = (double)hits / n;
        double missRatio = (double)faults[i] / n;
        cout << left << setw(10) << names[i]
             << setw(14) << faults[i]
             << setw(12) << hits
             << setw(12) << hitRatio
             << setw(12) << missRatio << endl;
    }
    cout << endl;
}

int main()
{
    cout << "Welcome to the OS Algorithms Simulator!" << endl;

    while (true)
    {
        cout << "Please enter your choice:" << endl;
        cout << "1. CPU Scheduling Algorithms" << endl;
        cout << "2. Contiguous Memory Allocation :" << endl;
        cout << "3. Page Replacement Algorithms:" << endl;
        cout << "4. Exit" << endl
        << endl;

        int choice;
        cin >> choice;        
        
        switch (choice)
        {
        case 1:
        {
            int n;
            cout<<endl<<"Enter the number of processes: ";
            cin >> n;
            if (n<=0){
                cout << "Number of processes must be a natural number greater than 0";
                return 0;
            }
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            vector<Process> p(n);
            cout<<"Enter Process arrival times"<<endl;
            for(int i=0; i<n; i++){
                p[i].id = i+1;
                cout<<"P"<<p[i].id<<" arrival time: ";
                p[i].at=read();
            }
            cout<<endl<<"Enter Process burst times"<<endl;
            for(int i=0; i<n; i++){
                cout<<"P"<<p[i].id<<" burst time: ";
                cin >> p[i].bt;
                p[i].rt = p[i].bt;
                p[i].ct = 0;
                p[i].wt = 0;
                p[i].tat = 0;
            }
            int quantum;
            cout<<endl<<"Enter Quantum time for Round Robin: " <<endl;
            cin >> quantum;
            fcfs(p);
            sjf(p);
            srtf(p);
            rr(p, quantum);
            break;
        }
        case 2:
            cout << endl
                 << "Choose a Contiguous Memory Allocation Method:" << endl;
            cout << "1. First Fit" << endl;
            cout << "2. Best Fit" << endl;
            cout << "3. Worst Fit" << endl;
            cout << "4. Back to Main Menu" << endl
                 << endl;

            int choice3;
            cin >> choice3;
            switch (choice3)
            {
            case 1:
                first_fit();
                break;
            case 2:
                best_fit();
                break;
            case 3:
                worst_fit();
                break;
            case 4:
                break;
            default:
                cout << "Invalid choice. Enter 1, 2, 3 or 4." << endl;
                continue;
            }
            break;
        case 3:
            cout << endl
                 << "Page Replacement Algorithms:" << endl;
            cout << "1. Run FIFO, Optimal and LRU and compare" << endl;
            cout << "2. Back to Main Menu" << endl
                 << endl;

            int choice4;
            cin >> choice4;
            switch (choice4)
            {
            case 1:
                runPageReplacement();
                break;
            case 2:
                break;
            default:
                cout << "Invalid choice. Enter 1 or 2." << endl;
                continue;
            }
            break;
        case 4:
            cout << "Exiting!!!!" << endl;
            break;
        default:
            cout << "Invalid choice. Enter 1, 2, 3 or 4." << endl;
        }
        if (choice == 4)
            break;
    }
    return 0;
}
