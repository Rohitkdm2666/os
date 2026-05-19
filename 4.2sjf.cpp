#include <iostream>
#include <vector>
using namespace std;

struct Process
{
    int pid;
    int at;    // Arrival Time
    int bt;    // Burst Time
    int ct;    // Completion Time
    int tat;   // Turn Around Time
    int wt;    // Waiting Time
    bool done; // Process completed or not
};

int main()
{
    int n;

    cout << "Enter number of processes: ";
    cin >> n;

    Process p[n];

    // Input
    for(int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;

        cout << "\nEnter Arrival Time and Burst Time for P"
             << p[i].pid << ": ";

        cin >> p[i].at >> p[i].bt;

        p[i].done = false;
    }
    
    int count = 0;
    int time = 0;
    
    float totalwt = 0, totaltat = 0;

    vector<int> arrct;
    arrct.push_back(0);
    
    cout << "\nGantt Chart\n";
    
    while(count<n){
        int idx = -1;
        int minbt = 9999;
        
        for(int i=0; i<n; i++){
            if(p[i].at <= time &&  p[i].bt < minbt && p[i].done == false){
                idx = i;
                minbt = p[i].bt;
            }
        }
        
        if(idx == -1){
            cout<<"| ideal ";
            
            time++;
            arrct.push_back(time);
        }else{
            
            time +=p[idx].bt;
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            
            arrct.push_back(time);
            
            totaltat += p[idx].tat;
            totalwt += p[idx].wt;
            
            p[idx].done = true;
            count++;
        }
    }
     cout << "|\n";

    // Time values
    for(int i = 0; i < arrct.size(); i++)
    {
        cout << arrct[i] << "   ";
    }

    // Table
    cout << "\n\nProcess\tAT\tBT\tCT\tTAT\tWT\n";

    for(int i = 0; i < n; i++)
    {
        cout << "P" << p[i].pid << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].ct << "\t"
             << p[i].tat << "\t"
             << p[i].wt << endl;
    }

    cout << "\nAverage TAT = " << totaltat / n;

    cout << "\nAverage WT = " << totalwt / n;

    return 0;
}


// #include <iostream>
// #include <vector>
// using namespace std;

// struct Process
// {
//     int pid;
//     int at;     // Arrival Time
//     int bt;     // Burst Time
//     int rt;     // Remaining Time
//     int ct;     // Completion Time
//     int tat;    // Turn Around Time
//     int wt;     // Waiting Time
//     bool done;  // Completed or not
// };

// int main()
// {
//     int n;

//     cout << "Enter number of processes: ";
//     cin >> n;

//     Process p[n];

//     // Input
//     for(int i = 0; i < n; i++)
//     {
//         p[i].pid = i + 1;

//         cout << "\nEnter Arrival Time and Burst Time for P"
//              << p[i].pid << ": ";

//         cin >> p[i].at >> p[i].bt;

//         p[i].rt = p[i].bt;

//         p[i].done = false;
//     }

//     int count = 0;
//     int time = 0;

//     float totalwt = 0, totaltat = 0;

//     vector<int> arrct;
//     arrct.push_back(0);

//     cout << "\nGantt Chart\n";

//     while(count < n)
//     {
//         int idx = -1;
//         int minrt = 9999;

//         // Find process with minimum remaining time
//         for(int i = 0; i < n; i++)
//         {
//             if(p[i].at <= time &&
//                p[i].rt < minrt &&
//                p[i].done == false)
//             {
//                 idx = i;
//                 minrt = p[i].rt;
//             }
//         }

//         // CPU Idle
//         if(idx == -1)
//         {
//             cout << "| Idle ";

//             time++;

//             arrct.push_back(time);
//         }
//         else
//         {
//             cout << "| P" << p[idx].pid << " ";

//             // Execute for 1 unit
//             p[idx].rt--;

//             time++;

//             arrct.push_back(time);

//             // Process completed
//             if(p[idx].rt == 0)
//             {
//                 p[idx].done = true;

//                 count++;

//                 p[idx].ct = time;

//                 p[idx].tat = p[idx].ct - p[idx].at;

//                 p[idx].wt = p[idx].tat - p[idx].bt;

//                 totaltat += p[idx].tat;

//                 totalwt += p[idx].wt;
//             }
//         }
//     }

//     cout << "|\n";

//     // Time values
//     for(int i = 0; i < arrct.size(); i++)
//     {
//         cout << arrct[i] << "   ";
//     }

//     // Table
//     cout << "\n\nProcess\tAT\tBT\tCT\tTAT\tWT\n";

//     for(int i = 0; i < n; i++)
//     {
//         cout << "P" << p[i].pid << "\t"
//              << p[i].at << "\t"
//              << p[i].bt << "\t"
//              << p[i].ct << "\t"
//              << p[i].tat << "\t"
//              << p[i].wt << endl;
//     }

//     cout << "\nAverage TAT = " << totaltat / n;

//     cout << "\nAverage WT = " << totalwt / n;

//     return 0;
// }