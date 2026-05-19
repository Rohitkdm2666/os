#include <iostream>
using namespace std;

int main()
{
    int n, frames;

    cout << "Enter number of pages: ";
    cin >> n;

    int pages[n];

    cout << "Enter page reference string:\n";

    for(int i = 0; i < n; i++)
    {
        cin >> pages[i];
    }

    cout << "Enter number of frames: ";
    cin >> frames;

    int frame[frames];

    // Initialize frames as empty
    for(int i = 0; i < frames; i++)
    {
        frame[i] = -1;
    }

    int index = 0;
    int faults = 0;

    // FIFO Page Replacement
    for(int i = 0; i < n; i++)
    {
        bool found = false;

        // Check if page already exists
        for(int j = 0; j < frames; j++)
        {
            if(frame[j] == pages[i])
            {
                found = true;
                break;
            }
        }

        // Page Fault
        if(found == false)
        {
            frame[index] = pages[i];

            index = (index + 1) % frames;

            faults++;
        }

        // Display Frames
        cout << "\n";

        for(int j = 0; j < frames; j++)
        {
            if(frame[j] != -1)
            {
                cout << frame[j] << " ";
            }
            else
            {
                cout << "- ";
            }
        }
    }

    cout << "\n\nTotal Page Faults = " << faults;

    return 0;
}


//lru
#include <iostream>
using namespace std;

int main()
{
    int n, frames;

    cout << "Enter number of pages: ";
    cin >> n;

    int pages[n];

    cout << "Enter page reference string:\n";

    for(int i = 0; i < n; i++)
    {
        cin >> pages[i];
    }

    cout << "Enter number of frames: ";
    cin >> frames;

    int frame[frames];
    int recent[frames];

    // Initialize frames
    for(int i = 0; i < frames; i++)
    {
        frame[i] = -1;
        recent[i] = -1;
    }

    int faults = 0;

    // LRU Page Replacement
    for(int i = 0; i < n; i++)
    {
        bool found = false;

        // Check page hit
        for(int j = 0; j < frames; j++)
        {
            if(frame[j] == pages[i])
            {
                found = true;

                recent[j] = i;

                break;
            }
        }

        // Page Fault
        if(found == false)
        {
            int lru = 0;

            // Find Least Recently Used page
            for(int j = 1; j < frames; j++)
            {
                if(recent[j] < recent[lru])
                {
                    lru = j;
                }
            }

            frame[lru] = pages[i];

            recent[lru] = i;

            faults++;
        }

        // Display Frames
        cout << "\n";

        for(int j = 0; j < frames; j++)
        {
            if(frame[j] != -1)
            {
                cout << frame[j] << " ";
            }
            else
            {
                cout << "- ";
            }
        }
    }

    cout << "\n\nTotal Page Faults = " << faults;

    return 0;
}

//optimal
#include <iostream>
using namespace std;

int main()
{
    int n, frames;

    cout << "Enter number of pages: ";
    cin >> n;

    int pages[n];

    cout << "Enter page reference string:\n";

    for(int i = 0; i < n; i++)
    {
        cin >> pages[i];
    }

    cout << "Enter number of frames: ";
    cin >> frames;

    int frame[frames];

    // Initialize frames
    for(int i = 0; i < frames; i++)
    {
        frame[i] = -1;
    }

    int faults = 0;
    
    for(int i=0; i<n; i++){
        bool found = false;
        for(int j=0; j<frames; j++){
            if(frame[j] == pages[i]){
                found = true;
                break;
            }
        }
        
        if(found == false){
            int pos = -1;
            int farthest = i+1;
            
            for(int j=0; j<frames; j++){
                int k;
                for(k=i+1; k<n; k++){
                    if(frame[j] == pages[k]){
                        if(k>farthest){
                            farthest = k;
                            pos = j;
                        }
                        break;
                    }
                }
                if(k == n){
                    pos = j;
                    break;
                }
                
                if(frame[j] == -1){
                    pos = j;
                    break;
                }
            }
            
            frame[pos] = pages[i];
            faults++;
        }
    // Display Frames
        cout << "\n";

        for(int j = 0; j < frames; j++)
        {
            if(frame[j] != -1)
            {
                cout << frame[j] << " ";
            }
            else
            {
                cout << "- ";
            }
        }
    }

    cout << "\n\nTotal Page Faults = " << faults;

    return 0;
}