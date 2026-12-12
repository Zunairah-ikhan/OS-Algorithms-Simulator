#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>
using namespace std;

// FIFO
int fifo(int frames, const vector<int> &refs)
{
    vector<int> mem; // mem: vector that represents the frames(the pages currently loaded in memory)
    int oldest = 0, faults = 0;
    for (int p : refs)
    {
        if (find(mem.begin(), mem.end(), p) != mem.end())
            continue; // hit (is the page already in memory?)
        faults++;
        if ((int)mem.size() < frames)
        {
            mem.push_back(p); // loads the image into the next empty frame
        }
        else
        {
            mem[oldest] = p; // On a fault with all frames full, one element gets overwritten with the new page- Overwrite page replacement
            oldest = (oldest + 1) % frames;
        }
    }
    return faults;
}

// LRU
int lru(int frames, const vector<int> &refs)
{
    vector<int> mem, lastUsed;
    int faults = 0;
    for (int i = 0; i < (int)refs.size(); i++)
    {
        int p = refs[i];
        auto it = find(mem.begin(), mem.end(), p);
        if (it != mem.end())
        { // hit: refresh recency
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

int optimal(int frames, const vector<int> &refs)
{
    vector<int> mem;
    int faults = 0, n = refs.size();
    for (int i = 0; i < n; i++)
    {
        int p = refs[i];
        if (find(mem.begin(), mem.end(), p) != mem.end())
            continue; // hit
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
                int next = n; // n means "never used again"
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
            mem[victim] = p; // replace the chosen page.
        }
    }
    return faults;
}

int main()
{
    int frames, n;
    cout << "Enter frame size: ";
    cin >> frames;
    cout << "Enter number of references: ";
    cin >> n;

    if (frames <= 0 || n <= 0)
    {
        cout << "Frame size and number of references must be positive.\n";
        return 1;
    }

    vector<int> refs(n);
    cout << "Enter reference string: ";
    for (int i = 0; i < n; i++)
        cin >> refs[i];

    string names[3] = {"FIFO", "Optimal", "LRU"};
    int faults[3] = {fifo(frames, refs), optimal(frames, refs), lru(frames, refs)}; // calls each algorithm exactly once and stores its fault count.

    cout << "\n"
         << left << setw(10) << "Algorithm"
         << setw(14) << "Page Faults"
         << setw(12) << "Hits"
         << setw(12) << "Hit Ratio"
         << setw(12) << "Miss Ratio" << "\n";
    cout << string(60, '-') << "\n";

    cout << fixed << setprecision(2);
    for (int i = 0; i < 3; i++)
    {
        int hits = n - faults[i];
        double hitRatio = (double)hits / n; // the (double) cast prevents integer division, which would give 0
        double missRatio = (double)faults[i] / n;
        cout << left << setw(10) << names[i]
             << setw(14) << faults[i]
             << setw(12) << hits
             << setw(12) << hitRatio
             << setw(12) << missRatio << "\n";
    }
    return 0;
}