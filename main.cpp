#include <iostream>
#include <sstream>
#include <vector>
using namespace std;




//1. CPU SCHEDULING ALGORITHMS
struct Process{
    int id; //unique process identifier i.e. PID
    int at; //arrival time
    int bt; //burst time
    int rt; //remaining time, for Preemptive SJF
    int ct; //completion time
    int wt; //waiting time
    int tat; //turnaround time
};
struct GanttBlock{
    string name;
    int start;
    int end;
};
int read(int defaultInt){
    string s;
    getline(cin, s);
    if(s.empty()) return defaultInt;
    stringstream ss(s);
    int val;
    if(ss >> val) return val;
    return defaultInt;
}
void addGanttBlock(vector<GanttBlock>& chart, const string& name, int startTime, int endTime){
    if(startTime >= endTime) return;
    if(!chart.empty() && chart.back().name == name && chart.back().end == startTime){
        chart.back().end = endTime;
    } else {
        chart.push_back({name, startTime, endTime});
    }
}
void print(const string& algo, const vector<Process>& process, const vector<GanttBlock>& chart){
    cout<<endl<<algo<<" Algorithm"<<endl;
    cout<<endl<<"Gantt Chart"<<endl;
    for(const auto& block : chart){
        cout<<"|"<<block.name<<" ("<<block.start<<"-"<<block.end<<") ";
    }
    cout<<"|"<<endl;
    cout<<"Calculations Table: "<<endl;
    cout<<"__________________________________________________________________________________________"<<endl;
    cout<<"Process\tArrival Time\tBurst Time\nWaiting Time\tTurnaround Time"<<endl;
    cout<<"__________________________________________________________________________________________"<<endl;
    double sum_wt, sum_tat = 0.0;
    for(const auto& p : process){
        sum_wt+=p.wt;
        sum_tat+=p.tat;
        cout<<"P"<<p.id<<"\t"<<p.at<<"\t\t"<<p.bt<<"\t\t"<<p.wt<<"\t\t"<<p.tat<<"\n";
    }
    int n = static_cast<int>(process.size());
    cout<<endl<<"Average Waiting Time: "<<sum_wt/n<<endl;
    cout<<endl<<"Average Turnaround Time: "<<sum_tat/n<<endl;
}

//1.1 FCFS
//1.2 Non-Preemptive SJF
//1.3 Preeptive SJF
//1.4 RR




//2. CONTIGUOUS MEMORY ALLOCATION ALGORITHMS





//3. PAGE REPLACEMENT ALGORITHMS





int main() {
    cout<<"Welcome to the OS Algorithms Simulator!"<<endl;

    while(true){
        cout<<"Please enter your choice:"<<endl;
        cout<<"1. CPU Scheduling Algorithms"<<endl;
        cout<<"2. Contiguous Memory Allocation :"<<endl;
        cout<<"3. Page Replacement Algorithms:"<<endl;
        cout<<"4. Exit"<<endl<<endl;

        int choice;
        cin>>choice;
        switch (choice) {
            case 1:
                cout<<"Choose a CPU Scheduling Algorithm:"<<endl;
                //call all algos
                break;
            case 2:
                cout<<endl<<"Choose a Contiguous Memory Allocation Method:"<<endl;
                cout<<"1. First Fit"<<endl;
                cout<<"2. Best Fit"<<endl;
                cout<<"3. Worst Fit"<<endl;
                cout<<"4. Back to Main Menu"<<endl<<endl;

                int choice3;
                cin>>choice3;
                switch(choice3) {
                    case 1:
                        //first_fit();
                        break;
                    case 2:
                        //best_fit();
                        break;
                    case 3:
                        //worst_fit();
                        break;
                    case 4:
                        break;
                    default:
                        cout << "Invalid choice. Enter 1, 2, 3 or 4." << endl;
                        continue;
                }
                break;
            case 3:
                cout<<"Choose a Page Replacement Algorithm:"<<endl;
                cout<<"1. First-In-First-Out (FIFO) Algorithm"<<endl;
                cout<<"2. Optimal Algorithm"<<endl;
                cout<<"3. Least Recently Used (LRU) Algorithm"<<endl;
                cout<<"4. Back to Main Menu"<<endl<<endl;

                int choice4;
                cin>>choice4;
                switch(choice4) {
                    case 1:
                        //fifo();
                        break;
                    case 2:
                        //optimal();
                        break;
                    case 3:
                        //lru();
                        break;
                    case 4:
                        break;
                    default:
                        cout << "Invalid choice. Enter 1, 2, 3 or 4." << endl;
                        continue;
                }
                break;
            case 4:
                cout<<"Exiting!!!!"<<endl;
                break;
            default:
                cout << "Invalid choice. Enter 1, 2, 3 or 4." << endl;
        }
        if (choice == 4) break;
    }
    return 0;
}