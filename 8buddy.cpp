// #include <iostream>
// #include <cmath>
// using namespace std;

// int main(){
//     int size;
//     int n;
    
//     cout<<"enter size: ";
//     cin>>size;
    
//     cout<<"enter processes: ";
//     cin>>n;
    
//     int p[n], alloc[n];
    
//     for(int i=0; i<n; i++){
//         cin>>p[i];
//     }
    
//     for(int i=0; i<n; i++){
//         int s = p[i];
//         int block = pow(2, ceil(log2(s)));
//         if(size >= block){
//             size -= block;
//             alloc[i] = block;
//         }else{
//             alloc[i] = -1;
//         }
//     }
//     cout<<"pid\tpsize\tblock\n";
//     for(int i=0; i<n; i++){
//         cout<<i<<"\t  "<<p[i]<<"\t    "<<alloc[i]<<endl; 
//     }
    
    
    
    
//     return 0;
// }


#include <iostream>
#include <vector>
#include <cmath>
#include <climits>
using namespace std;

class BuddySystem {

    int totalMemory;

    vector<int> freeBlocks;
    vector<int> allocatedBlocks;

public:

    BuddySystem(int size) {

        totalMemory = size;

        freeBlocks.push_back(size);
    }

    // NEXT POWER OF 2
    int nextPowerOf2(int size) {

        return pow(2, ceil(log2(size)));
    }

    // BEST FIT ALLOCATION
    void allocate(int processSize) {

        int required = nextPowerOf2(processSize);

        cout << "\nRequesting "
             << processSize
             << " KB\n";

        int bestIndex = -1;
        int bestBlock = INT_MAX;

        // BEST-FIT: search from START to END (smallest block >= required)
        for (size_t i = 0; i < freeBlocks.size(); ++i) {
            if (freeBlocks[i] >= required &&
                freeBlocks[i] < bestBlock) {

                bestBlock = freeBlocks[i];
                bestIndex = (int)i;
            }
        }

        // no block found
        if (bestIndex == -1) {

            cout << "Memory Allocation Failed!\n";
            return;
        }

        int block = freeBlocks[bestIndex];

        freeBlocks.erase(freeBlocks.begin() + bestIndex);

        // split until required size
        while (block > required) {

            block /= 2;

            freeBlocks.push_back(block);

            cout << "Splitting into two "
                 << block
                 << " KB blocks\n";
        }

        allocatedBlocks.push_back(block);

        cout << "Allocated "
             << block
             << " KB\n";

        cout << "Internal Fragmentation: "
             << block - processSize
             << " KB\n";
    }

    // DEALLOCATE
    void deallocate(int size) {

        int blockSize = nextPowerOf2(size);

        bool found = false;

        for (int i = 0; i < allocatedBlocks.size(); i++) {

            if (allocatedBlocks[i] == blockSize) {

                allocatedBlocks.erase(
                    allocatedBlocks.begin() + i
                );

                found = true;

                break;
            }
        }

        if (!found) {

            cout << "Block not found!\n";
            return;
        }

        freeBlocks.push_back(blockSize);

        //merge buddies
        for (size_t i = 0; i < freeBlocks.size(); ++i) {
            for (size_t j = i + 1; j < freeBlocks.size(); ++j) {

                if (freeBlocks[i] == freeBlocks[j]) {

                    int buddySize = freeBlocks[i] * 2;

                    if (buddySize <= totalMemory) {

                        freeBlocks.erase(
                            freeBlocks.begin() + j
                        );

                        freeBlocks.erase(
                            freeBlocks.begin() + i
                        );

                        freeBlocks.push_back(buddySize);

                        cout << "Merged into "
                             << buddySize
                             << " KB block\n";

                        // restart merging
                        i = -1;
                        break;
                    }
                }
            }
        }

        cout << "Deallocated "
             << blockSize
             << " KB\n";
    }

    // DISPLAY
    void display() {

        cout << "\n--- Free Blocks ---\n";

        for (int block : freeBlocks) {

            cout << block << " KB ";
        }

        cout << "\n";

        cout << "\n--- Allocated Blocks ---\n";

        for (int block : allocatedBlocks) {

            cout << block << " KB ";
        }

        cout << "\n";
    }
};

int main() {

    int totalSize;

    cout << "Enter Total Memory: ";
    cin >> totalSize;

    BuddySystem bs(totalSize);

    int choice;

    do {

        cout << "\n===== Buddy System =====\n";

        cout << "1. Allocate\n";
        cout << "2. Deallocate\n";
        cout << "3. Display\n";
        cout << "4. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1: {

            int size;

            cout << "Enter process size: ";
            cin >> size;

            bs.allocate(size);

            break;
        }

        case 2: {

            int size;

            cout << "Enter block size to free: ";
            cin >> size;

            bs.deallocate(size);

            break;
        }

        case 3:

            bs.display();
            break;

        case 4:

            cout << "Exiting...\n";
            break;

        default:

            cout << "Invalid choice!\n";
        }

    } while (choice != 4);

    return 0;
}