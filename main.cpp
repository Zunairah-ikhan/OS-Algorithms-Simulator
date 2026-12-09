#include <iostream>
using namespace std;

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
                cout<<"1. First Come First Serve (FCFS)"<<endl;
                cout<<"2. Shortest Job First (SJF Non-Preemptive)"<<endl;
                cout<<"3. Shortest Job First (SJF Preemptive)"<<endl;
                cout<<"4. Round Robin (RR)"<<endl;
                cout<<"5. Back to Main Menu"<<endl<<endl;

                int choice2;
                cin>>choice2;
                switch(choice2) {
                    case 1:
                        //fcfs();
                        break;
                    case 2:
                        //sjf_p();
                        break;
                    case 3:
                       // sjf_np();
                        break;
                    case 4:
                        //rr();
                        break;
                    case 5:
                        break;
                    default:
                        cout << "Invalid choice!!! Enter 1, 2, 3, 4 or 5." << endl;
                        continue;
                }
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