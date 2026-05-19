#include <iostream>
#include <vector>
using namespace std;

struct Process
{
    int pid;
    int at;     // Arrival Time
    int bt;     // Burst Time
    int rt;     // Remaining Time
    int ct;     // Completion Time
    int tat;    // Turn Around Time
    int wt;     // Waiting Time
};

int main()
{
    int n, tq;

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

        p[i].rt = p[i].bt;
    }

    cout << "\nEnter Time Quantum: ";
    cin >> tq;

    int time = 0;
    int completed = 0;

    float totalwt = 0, totaltat = 0;

    vector<int> arrct;
    arrct.push_back(0);

    cout << "\nGantt Chart\n";

    while(completed < n)
    {
        bool found = false;

        for(int i = 0; i < n; i++)
        {
            // Process available and not finished
            if(p[i].at <= time && p[i].rt > 0)
            {
                found = true;

                cout << "| P" << p[i].pid << " ";

                // Execute for Time Quantum
                if(p[i].rt > tq)
                {
                    time += tq;
                    p[i].rt -= tq;
                }
                else
                {
                    time += p[i].rt;

                    p[i].rt = 0;

                    p[i].ct = time;

                    p[i].tat = p[i].ct - p[i].at;

                    p[i].wt = p[i].tat - p[i].bt;

                    totaltat += p[i].tat;
                    totalwt += p[i].wt;

                    completed++;
                }

                arrct.push_back(time);
            }
        }

        // CPU Idle
        if(found == false)
        {
            cout << "| Idle ";

            time++;

            arrct.push_back(time);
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