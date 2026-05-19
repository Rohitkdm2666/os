#include <iostream>
using namespace std;

int main()
{
    int nb, np;

    cout << "Enter number of memory blocks: ";
    cin >> nb;

    int block[nb];

    cout << "Enter block sizes:\n";

    for(int i = 0; i < nb; i++)
    {
        cin >> block[i];
    }

    cout << "Enter number of processes: ";
    cin >> np;

    int process[np];

    cout << "Enter process sizes:\n";

    for(int i = 0; i < np; i++)
    {
        cin >> process[i];
    }

    int allocation[np];

    for(int i = 0; i < np; i++)
    {
        allocation[i] = -1;
    }

    // First Fit
    for(int i = 0; i < np; i++)
    {
        for(int j = 0; j < nb; j++)
        {
            if(block[j] >= process[i])
            {
                allocation[i] = j;

                block[j] -= process[i];

                break;
            }
        }
    }

    cout << "\nProcess\tSize\tBlock\n";

    for(int i = 0; i < np; i++)
    {
        cout << "P" << i + 1 << "\t"
             << process[i] << "\t";

        if(allocation[i] != -1)
        {
            cout << allocation[i] + 1;
        }
        else
        {
            cout << "Not Allocated";
        }

        cout << endl;
    }

    return 0;
}

#include <iostream>
using namespace std;

int main()
{
    int nb, np;

    cout << "Enter number of memory blocks: ";
    cin >> nb;

    int block[nb];

    cout << "Enter block sizes:\n";

    for(int i = 0; i < nb; i++)
    {
        cin >> block[i];
    }

    cout << "Enter number of processes: ";
    cin >> np;

    int process[np];

    cout << "Enter process sizes:\n";

    for(int i = 0; i < np; i++)
    {
        cin >> process[i];
    }

    int allocation[np];

    for(int i = 0; i < np; i++)
    {
        allocation[i] = -1;
    }

    // Best Fit
    for(int i = 0; i < np; i++)
    {
        int best = -1;

        for(int j = 0; j < nb; j++)
        {
            if(block[j] >= process[i])
            {
                if(best == -1 || block[j] < block[best])
                {
                    best = j;
                }
            }
        }

        if(best != -1)
        {
            allocation[i] = best;

            block[best] -= process[i];
        }
    }

    cout << "\nProcess\tSize\tBlock\n";

    for(int i = 0; i < np; i++)
    {
        cout << "P" << i + 1 << "\t"
             << process[i] << "\t";

        if(allocation[i] != -1)
        {
            cout << allocation[i] + 1;
        }
        else
        {
            cout << "Not Allocated";
        }

        cout << endl;
    }

    return 0;
}

#include <iostream>
using namespace std;

int main()
{
    int nb, np;

    cout << "Enter number of memory blocks: ";
    cin >> nb;

    int block[nb];

    cout << "Enter block sizes:\n";

    for(int i = 0; i < nb; i++)
    {
        cin >> block[i];
    }

    cout << "Enter number of processes: ";
    cin >> np;

    int process[np];

    cout << "Enter process sizes:\n";

    for(int i = 0; i < np; i++)
    {
        cin >> process[i];
    }

    int allocation[np];

    for(int i = 0; i < np; i++)
    {
        allocation[i] = -1;
    }

    // Worst Fit
    for(int i = 0; i < np; i++)
    {
        int worst = -1;

        for(int j = 0; j < nb; j++)
        {
            if(block[j] >= process[i])
            {
                if(worst == -1 || block[j] > block[worst])
                {
                    worst = j;
                }
            }
        }

        if(worst != -1)
        {
            allocation[i] = worst;

            block[worst] -= process[i];
        }
    }

    cout << "\nProcess\tSize\tBlock\n";

    for(int i = 0; i < np; i++)
    {
        cout << "P" << i + 1 << "\t"
             << process[i] << "\t";

        if(allocation[i] != -1)
        {
            cout << allocation[i] + 1;
        }
        else
        {
            cout << "Not Allocated";
        }

        cout << endl;
    }

    return 0;
}

#include <iostream>
using namespace std;

int main()
{
    int nb, np;

    cout << "Enter number of memory blocks: ";
    cin >> nb;

    int block[nb];

    cout << "Enter block sizes:\n";

    for(int i = 0; i < nb; i++)
    {
        cin >> block[i];
    }

    cout << "Enter number of processes: ";
    cin >> np;

    int process[np];

    cout << "Enter process sizes:\n";

    for(int i = 0; i < np; i++)
    {
        cin >> process[i];
    }

    int allocation[np];

    for(int i = 0; i < np; i++)
    {
        allocation[i] = -1;
    }

    int lastIndex = 0;

    // Next Fit
    for(int i = 0; i < np; i++)
    {
        int count = 0;
        int j = lastIndex;

        while(count < nb)
        {
            if(block[j] >= process[i])
            {
                allocation[i] = j;

                block[j] -= process[i];

                lastIndex = j;

                break;
            }

            j = (j + 1) % nb;

            count++;
        }
    }

    cout << "\nProcess\tSize\tBlock\n";

    for(int i = 0; i < np; i++)
    {
        cout << "P" << i + 1 << "\t"
             << process[i] << "\t";

        if(allocation[i] != -1)
        {
            cout << allocation[i] + 1;
        }
        else
        {
            cout << "Not Allocated";
        }

        cout << endl;
    }

    return 0;
}