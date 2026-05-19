#include <iostream>
using namespace std;

int main()
{
    int n, m;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resources: ";
    cin >> m;

    int alloc[n][m];
    int max[n][m];
    int need[n][m];
    int avail[m];

    // Allocation Matrix
    cout << "\nEnter Allocation Matrix:\n";

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
        {
            cin >> alloc[i][j];
        }
    }

    // Max Matrix
    cout << "\nEnter Max Matrix:\n";

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
        {
            cin >> max[i][j];
        }
    }

    // Available Resources
    cout << "\nEnter Available Resources:\n";

    for(int i = 0; i < m; i++)
    {
        cin >> avail[i];
    }

    // Calculate Need Matrix
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
        {
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    bool finish[n] = {false};

    int safeseq[n];

    int count = 0;

    while(count < n)
    {
        bool found = false;

        for(int i = 0; i < n; i++)
        {
            if(finish[i] == false)
            {
                bool possible = true;

                // Check Need <= Available
                for(int j = 0; j < m; j++)
                {
                    if(need[i][j] > avail[j])
                    {
                        possible = false;
                        break;
                    }
                }

                // Process can execute
                if(possible)
                {
                    // Release allocated resources
                    for(int j = 0; j < m; j++)
                    {
                        avail[j] += alloc[i][j];
                    }

                    safeseq[count] = i;

                    count++;

                    finish[i] = true;

                    found = true;
                }
            }
        }

        // Unsafe State
        if(found == false)
        {
            cout << "\nSystem is NOT in Safe State";

            return 0;
        }
    }

    // Safe State
    cout << "\nSystem is in Safe State\n";

    cout << "\nSafe Sequence:\n";

    for(int i = 0; i < n; i++)
    {
        cout << "P" << safeseq[i];

        if(i != n - 1)
        {
            cout << " -> ";
        }
    }

    // Need Matrix
    cout << "\n\nNeed Matrix:\n";

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
        {
            cout << need[i][j] << " ";
        }

        cout << endl;
    }

    return 0;
}

//deadlock
// #include <iostream>
// using namespace std;

// int main()
// {
//     int n, m;

//     cout << "Enter number of processes: ";
//     cin >> n;

//     cout << "Enter number of resources: ";
//     cin >> m;

//     int alloc[n][m];
//     int request[n][m];
//     int avail[m];

//     // Allocation Matrix
//     cout << "\nEnter Allocation Matrix:\n";

//     for(int i = 0; i < n; i++)
//     {
//         for(int j = 0; j < m; j++)
//         {
//             cin >> alloc[i][j];
//         }
//     }

//     // Request Matrix
//     cout << "\nEnter Request Matrix:\n";

//     for(int i = 0; i < n; i++)
//     {
//         for(int j = 0; j < m; j++)
//         {
//             cin >> request[i][j];
//         }
//     }

//     // Available Resources
//     cout << "\nEnter Available Resources:\n";

//     for(int i = 0; i < m; i++)
//     {
//         cin >> avail[i];
//     }

//     bool finish[n];

//     // Initialize finish array
//     for(int i = 0; i < n; i++)
//     {
//         bool empty = true;

//         for(int j = 0; j < m; j++)
//         {
//             if(alloc[i][j] != 0)
//             {
//                 empty = false;
//                 break;
//             }
//         }

//         if(empty)
//         {
//             finish[i] = true;
//         }
//         else
//         {
//             finish[i] = false;
//         }
//     }

//     int count = 0;

//     while(count < n)
//     {
//         bool found = false;

//         for(int i = 0; i < n; i++)
//         {
//             if(finish[i] == false)
//             {
//                 bool possible = true;

//                 // Check Request <= Available
//                 for(int j = 0; j < m; j++)
//                 {
//                     if(request[i][j] > avail[j])
//                     {
//                         possible = false;
//                         break;
//                     }
//                 }

//                 // Process can execute
//                 if(possible)
//                 {
//                     // Release allocated resources
//                     for(int j = 0; j < m; j++)
//                     {
//                         avail[j] += alloc[i][j];
//                     }

//                     finish[i] = true;

//                     found = true;

//                     count++;
//                 }
//             }
//         }

//         // No process can execute
//         if(found == false)
//         {
//             break;
//         }
//     }

//     bool deadlock = false;

//     cout << "\nDeadlocked Processes:\n";

//     for(int i = 0; i < n; i++)
//     {
//         if(finish[i] == false)
//         {
//             cout << "P" << i << " ";

//             deadlock = true;
//         }
//     }

//     if(deadlock == false)
//     {
//         cout << "No Deadlock";
//     }

//     return 0;
// }