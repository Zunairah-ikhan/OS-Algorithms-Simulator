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
    cout << "Calculations Table: " << endl;
    cout << "__________________________________________________________________________________________" << endl;
    cout << "Process\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time" << endl;
    cout << "__________________________________________________________________________________________" << endl;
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

// 1.3 Preeptive SJF

// 1.4 RR



// 2. CONTIGUOUS MEMORY ALLOCATION ALGORITHMS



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
            cout << "Running CPU Scheduling Algorithm:" << endl;
            fcfs(p);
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
                // first_fit();
                break;
            case 2:
                // best_fit();
                break;
            case 3:
                // worst_fit();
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