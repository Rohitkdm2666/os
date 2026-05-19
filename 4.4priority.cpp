#include <iostream>
#include <vector>
using namespace std;

struct Process
{
    int pid;
    int at;      // Arrival Time
    int bt;      // Burst Time
    int pr;      // Priority
    int ct;      // Completion Time
    int tat;     // Turn Around Time
    int wt;      // Waiting Time
    bool done;   // Completed or not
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

        cout << "\nEnter Arrival Time, Burst Time and Priority for P"
             << p[i].pid << ": ";

        cin >> p[i].at >> p[i].bt >> p[i].pr;

        p[i].done = false;
    }

    int count = 0;
    int time = 0;

    float totalwt = 0, totaltat = 0;

    vector<int> arrct;
    arrct.push_back(0);

    cout << "\nGantt Chart\n";

    while(count < n)
    {
        int idx = -1;
        int highpr = 9999;

        // Find highest priority process
        // Smaller number = Higher priority
        for(int i = 0; i < n; i++)
        {
            if(p[i].at <= time &&
               p[i].pr < highpr &&
               p[i].done == false)
            {
                idx = i;
                highpr = p[i].pr;
            }
        }

        // CPU Idle
        if(idx == -1)
        {
            cout << "| Idle ";

            time++;

            arrct.push_back(time);
        }
        else
        {
            cout << "| P" << p[idx].pid << " ";

            time += p[idx].bt;

            arrct.push_back(time);

            p[idx].ct = time;

            p[idx].tat = p[idx].ct - p[idx].at;

            p[idx].wt = p[idx].tat - p[idx].bt;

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
    cout << "\n\nProcess\tAT\tBT\tPR\tCT\tTAT\tWT\n";

    for(int i = 0; i < n; i++)
    {
        cout << "P" << p[i].pid << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].pr << "\t"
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
//     int at;      // Arrival Time
//     int bt;      // Burst Time
//     int rt;      // Remaining Time
//     int pr;      // Priority
//     int ct;      // Completion Time
//     int tat;     // Turn Around Time
//     int wt;      // Waiting Time
//     bool done;   // Completed or not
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

//         cout << "\nEnter Arrival Time, Burst Time and Priority for P"
//              << p[i].pid << ": ";

//         cin >> p[i].at >> p[i].bt >> p[i].pr;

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
//         int highpr = 9999;

//         // Find highest priority process
//         // Smaller number = Higher priority
//         for(int i = 0; i < n; i++)
//         {
//             if(p[i].at <= time &&
//                p[i].done == false &&
//                p[i].pr < highpr)
//             {
//                 idx = i;
//                 highpr = p[i].pr;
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
//     cout << "\n\nProcess\tAT\tBT\tPR\tCT\tTAT\tWT\n";

//     for(int i = 0; i < n; i++)
//     {
//         cout << "P" << p[i].pid << "\t"
//              << p[i].at << "\t"
//              << p[i].bt << "\t"
//              << p[i].pr << "\t"
//              << p[i].ct << "\t"
//              << p[i].tat << "\t"
//              << p[i].wt << endl;
//     }

//     cout << "\nAverage TAT = " << totaltat / n;

//     cout << "\nAverage WT = " << totalwt / n;

//     return 0;
// }