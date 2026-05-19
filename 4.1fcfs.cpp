#include <iostream>
#include <vector>
using namespace std;

struct Process
{
    int pid;
    int at;   // Arrival Time
    int bt;   // Burst Time
    int ct;   // Completion Time
    int tat;  // Turn Around Time
    int wt;   // Waiting Time
};

int main()
{
    int n;

    cout << "Enter number of processes: ";
    cin >> n;

    Process p[n], temp;

    // Input
    for(int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;

        cout << "\nEnter Arrival Time and Burst Time for P"
             << p[i].pid << ": ";

        cin >> p[i].at >> p[i].bt;
    }

    // Sort according to Arrival Time
    for(int i = 0; i < n - 1; i++)
    {
        for(int j = i + 1; j < n; j++)
        {
            if(p[i].at > p[j].at)
            {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }
    
    int time = 0;
    float totalwt=0, totaltat=0;
    
    vector<int> arrct;
    arrct.push_back(0);
    
    cout<<"Gantt Chart\n";
    
    for(int i=0; i<n; i++){
        if(time<p[i].at){
            cout<<"| Ideal";
            time = p[i].at;
            arrct.push_back(time);
        }
        
        cout<<" | P"<<p[i].pid<<" ";
        
        time += p[i].bt;
        arrct.push_back(time);
        
        p[i].ct = time;
        p[i].tat = p[i].ct - p[i].at;
        
        p[i].wt = p[i].tat - p[i].bt;
        
        totaltat += p[i].tat;
        totalwt += p[i].wt;
    }
    
    cout<<"   |\n";
    
    for(int i=0; i<arrct.size(); i++){
        cout<<arrct[i]<<"   "; 
    }
    
    // Table
    cout << "\n\nProcess\tAT\tBT\tCT\tTAT\tWT\n";

    for(int i = 0; i < n; i++)
    {
        cout << "P" << p[i].pid << "\t     "
             << p[i].at << "\t "
             << p[i].bt << "\t "
             << p[i].ct << "\t "
             << p[i].tat << "\t "
             << p[i].wt << endl;
    }

    cout << "\nAverage TAT = " << totaltat / n;

    cout << "\nAverage WT = " << totalwt / n;

    return 0;
    
    
}